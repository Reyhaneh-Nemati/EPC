#include "EPC_Unit.h"
#include <cmath>

void EPC_Unit::process() {
    done.write(false);
    result_val.write(0.0);
    for(int i=0; i<MAX_DIMENSIONS; i++) result_pos[i].write(0.0);
    wait();

    while(true) {
        while(!start.read()) wait();

        int dims = active_dims.read();
        int mode = operation_mode.read();
        int f_type = func_type.read();
        float mu_val = param_mu.read();
        float m_val = param_mutation.read();
        float low = bound_low.read();
        float high = bound_high.read();
        float rnd = rand_val.read();

        // MODE 0: Calc Cost
        if (mode == OP_CALC_COST) {
            float sum = 0.0;
            if (f_type == FUNC_SPHERE) {
                for(int i=0; i<dims; i++) {
                    float val = current_pos[i].read();
                    sum += val * val;
                    wait();
                }
            }
            else if (f_type == FUNC_ROSENBROCK) {
                // توجه: در محاسبه هزینه، شافل نباید تاثیر بگذارد (که در CPU هندل کردیم)
                // اینجا داده‌ها مرتب می‌آیند
                for(int i=0; i < dims-1; i++) {
                    float xi = current_pos[i].read();
                    float xi_next = current_pos[i+1].read();
                    float term1 = 100.0 * pow((xi_next - xi*xi), 2);
                    float term2 = pow((xi - 1), 2);
                    sum += term1 + term2;
                    wait(2);
                }
            }
            result_val.write(sum);
        }

        // MODE 1: Update Pos (Python Logic)
        else if (mode == OP_UPDATE_POS) {
            float u_vec = (rnd * 2.0f) - 1.0f;
            float mutation_term = m_val * u_vec;

            for(int i = 0; i < dims; i += 2) {
                // در اینجا جفت‌ها (i, i+1) پردازش می‌شوند.
                // چون CPU ورودی‌ها را شافل کرده، این یعنی ما داریم 
                // دو بُعد کاملا تصادفی را با هم جفت می‌کنیم.
                
                if (i + 1 >= dims) { // تک مانده
                    float x_curr = current_pos[i].read();
                    float y_curr = current_pos[0].read(); 
                    float x_best = best_pos[i].read();
                    float y_best = best_pos[0].read();
                    wait();

                    float dx = x_best - x_curr;
                    float dy = y_best - y_curr;
                    float dist = std::sqrt(dx*dx + dy*dy);
                    
                    float theta_curr = std::atan2(y_curr, x_curr);
                    float theta_best = std::atan2(y_best, x_best);
                    
                    float Q = std::exp(-mu_val * dist);
                    wait(2);

                    float theta_new = theta_curr + Q * (theta_best - theta_curr);
                    
                    // *** منطق پایتون: Scale Factor = 1 - Q ***
                    float scale_factor = (1.0f - Q);
                    if (scale_factor < 0.0f) scale_factor = 0.0f; // Safety

                    float r_k = SPIRAL_PARAM_A * std::exp(SPIRAL_PARAM_B * theta_new) * scale_factor;
                    float spiral_x = r_k * std::cos(theta_new); 
                    
                    // در پایتون x_new = spiral_x بود، اما در EPC اصلی تفاضلی است.
                    // اینجا فرمول EPC اصلی را با Scale ترکیب می‌کنیم:
                    // چون r_k شعاع است، به عنوان فاصله نسبی استفاده می‌کنیم
                    float new_x = x_best - spiral_x + mutation_term;

                    if(new_x > high) new_x = high;
                    if(new_x < low)  new_x = low;

                    result_pos[i].write(new_x);
                    wait();
                    continue;
                }

                // جفت نرمال
                float x_curr = current_pos[i].read();
                float y_curr = current_pos[i+1].read();
                float x_best = best_pos[i].read();
                float y_best = best_pos[i+1].read();
                wait();

                float dx = x_best - x_curr;
                float dy = y_best - y_curr;
                float dist = std::sqrt(dx*dx + dy*dy);
                
                float theta_curr = std::atan2(y_curr, x_curr);
                float theta_best = std::atan2(y_best, x_best);
                wait(2);

                float Q = std::exp(-mu_val * dist);
                float theta_new = theta_curr + Q * (theta_best - theta_curr);

                // *** Python Scale Logic ***
                float scale_factor = (1.0f - Q);
                if (scale_factor < 0.0f) scale_factor = 0.0f;

                // در کد پایتون از Log spiral استفاده شده بود: r = a * e^(b*theta)
                // ما هم اینجا همان را شبیه‌سازی می‌کنیم
                float r_k = dist * scale_factor; // ساده سازی شده برای SystemC (فاصله * ضریب کاهش)

                float spiral_x = r_k * std::cos(theta_new + SPIRAL_PARAM_B);
                float spiral_y = r_k * std::sin(theta_new + SPIRAL_PARAM_B);

                float new_x = x_best - spiral_x + mutation_term;
                float new_y = y_best - spiral_y + mutation_term;

                if(new_x > high) new_x = high;
                if(new_x < low)  new_x = low;
                if(new_y > high) new_y = high;
                if(new_y < low)  new_y = low;

                result_pos[i].write(new_x);
                result_pos[i+1].write(new_y);
                wait();
            }
        }

        done.write(true);
        while(start.read()) wait();
        done.write(false);
        wait();
    }
}