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
        
        // خواندن عدد تصادفی پایه
        float rnd_raw = rand_val.read();

        // ====================================================
        // MODE 0: CALC_COST
        // ====================================================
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

        // ====================================================
        // MODE 1: UPDATE_POS (Improved Algorithm)
        // ====================================================
        else if (mode == OP_UPDATE_POS) {
            
            // --- بهبود ۱: تولید نویز با نگاشت آشوب (Logistic Map Idea) ---
            // این کار باعث می‌شود توزیع نویز متنوع‌تر از رندوم ساده باشد
            // فرمول ساده شده آشوب: 3.99 * x * (1-x)
            // نگاشت بازه [0,1] به [-1,1] با طعم آشوب:
            float chaotic_factor = 3.99f * rnd_raw * (1.0f - rnd_raw); 
            
            // اگر عدد خیلی کوچک شد (گیر کردن)، یک شوک کوچک بده
            if (chaotic_factor < 0.01f) chaotic_factor = 0.5f;

            // تبدیل به بازه جهت‌دار [-1, 1]
            float u_vec;
            if (rnd_raw > 0.5) u_vec = chaotic_factor;
            else u_vec = -chaotic_factor;

            float mutation_term = m_val * u_vec;


            for(int i = 0; i < dims; i += 2) {
                
                // --- استراتژی PIVOT (برای ابعاد فرد) ---
                if (i + 1 >= dims) {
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

                    // --- بهبود ۲: ترمز نرم (Soft Braking) ---
                    // به جای (1-Q) خالص، از فرمول زیر استفاده می‌کنیم:
                    // Scale = 0.2 + 0.8 * (1 - Q)
                    // این یعنی حتی اگر کاملاً چسبیده باشیم (Q=1)، هنوز 0.2 آزادی حرکت داریم
                    // این جلوی گیر کردن در Rosenbrock را می‌گیرد.
                    float scale = 0.2f + 0.8f * (1.0f - Q);

                    float theta_new = theta_curr + Q * (theta_best - theta_curr);
                    
                    // اعمال Scale
                    float spiral_x = (dist * scale) * std::cos(theta_new + SPIRAL_PARAM_B);
                    
                    float new_x = x_best - spiral_x + mutation_term;

                    if(new_x > high) new_x = high;
                    if(new_x < low)  new_x = low;

                    result_pos[i].write(new_x);
                    wait();
                    continue;
                }

                // --- استراتژی NORMAL ---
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

                // --- اعمال ترمز نرم اینجا هم ---
                float scale = 0.2f + 0.8f * (1.0f - Q);

                float spiral_x = (dist * scale) * std::cos(theta_new + SPIRAL_PARAM_B);
                float spiral_y = (dist * scale) * std::sin(theta_new + SPIRAL_PARAM_B);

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