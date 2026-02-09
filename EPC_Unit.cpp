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
        else if (mode == OP_UPDATE_POS) {
            float rnd = rand_val.read(); 

            float u_vec = (rnd * 2.0) - 1.0; 
            
            float mutation_term = m_val * u_vec;

            for(int i = 0; i < dims; i += 2) {
                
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

                    float theta_new = theta_curr + Q * (theta_best - theta_curr);
                    float spiral_x = dist * std::cos(theta_new + SPIRAL_PARAM_B);
                    
                    float new_x = x_best - spiral_x + mutation_term;

                    if(new_x > UPPER_BOUND) new_x = UPPER_BOUND;
                    if(new_x < LOWER_BOUND) new_x = LOWER_BOUND;

                    result_pos[i].write(new_x);
                    wait();
                    continue;
                }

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

                float spiral_x = dist * std::cos(theta_new + SPIRAL_PARAM_B);
                float spiral_y = dist * std::sin(theta_new + SPIRAL_PARAM_B);

                float new_x = x_best - spiral_x + mutation_term;
                float new_y = y_best - spiral_y + mutation_term;

                if(new_x > UPPER_BOUND) new_x = UPPER_BOUND;
                if(new_x < LOWER_BOUND) new_x = LOWER_BOUND;
                if(new_y > UPPER_BOUND) new_y = UPPER_BOUND;
                if(new_y < LOWER_BOUND) new_y = LOWER_BOUND;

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