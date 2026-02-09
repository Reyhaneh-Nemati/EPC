#include "CPU.h"

void CPU::cpu_logic() {
    hw_start.write(false);
    monitor_iter_done.write(false);
    monitor_best_cost.write(0.0);
    wait();

    while(true) {
        while(!sys_start.read()) wait();

        bool minimize = cfg_minimize_mode.read();
        float bound_l = cfg_bound_low.read();
        float bound_h = cfg_bound_high.read();
        int dims = cfg_dims.read();
        int f_type = cfg_func.read();
        int pop_size = cfg_pop_size.read();
        int max_iter = cfg_max_iter.read();
        float target_val = cfg_target_err.read(); 

        if (pop_size > MAX_POPULATION) pop_size = MAX_POPULATION;
        
        hw_dims.write(dims);
        hw_func_type.write(f_type);
        hw_bound_low.write(bound_l);
        hw_bound_high.write(bound_h);


        for(int i=0; i < pop_size; i++) {
            population[i].initialize_random(dims, bound_l, bound_h);
        }

        if (minimize) {
            global_best.cost = 1.0e9;
        } else {
            global_best.cost = -1.0e9; 
        }

        for(int iter=0; iter < max_iter; iter++) {
            
            float progress = (float)iter / (float)(max_iter - 1);
            float current_val = PARAMS_START - progress * (PARAMS_START - PARAMS_END);
            
            hw_param_mu.write(current_val);
            hw_param_mut.write(current_val);

            hw_mode.write(OP_CALC_COST);
            
            for(int i=0; i < pop_size; i++) {
                for(int d=0; d<dims; d++) hw_current_pos[d].write(population[i].position[d]);
                hw_start.write(true);
                do { wait(); } while(!hw_done.read());
                
                float current_cost = hw_res_val.read();
                population[i].cost = current_cost;
                
                hw_start.write(false);
                wait();

                if (minimize) {
                    if (current_cost < global_best.cost) {
                        global_best = population[i];
                    }
                } else {
                    if (current_cost > global_best.cost) {
                        global_best = population[i];
                    }
                }
            }
            monitor_best_cost.write(global_best.cost);

            bool stop_condition = false;
            if (minimize) {
                if (global_best.cost <= target_val) stop_condition = true;
            } else {
                if (global_best.cost >= target_val) stop_condition = true;
            }

            if (stop_condition && iter > 5) {
                monitor_iter_done.write(true);
                wait();
                monitor_iter_done.write(false);
                std::cout << "[CPU] Target Reached! Iter: " << iter+1 << " | Value: " << global_best.cost << std::endl;
                break; 
            }

            hw_mode.write(OP_UPDATE_POS);
            for(int i=0; i < pop_size; i++) {
                for(int d=0; d<dims; d++) {
                    hw_current_pos[d].write(population[i].position[d]);
                    hw_best_pos[d].write(global_best.position[d]);
                }
                float rnd = static_cast<float>(rand()) / static_cast<float>(RAND_MAX);
                hw_rand.write(rnd);
                hw_start.write(true);
                do { wait(); } while(!hw_done.read());
                
                for(int d=0; d<dims; d++) population[i].position[d] = hw_res_pos[d].read();
                
                hw_start.write(false);
                wait();
            }

            monitor_iter_done.write(true);
            wait();
            monitor_iter_done.write(false);
        }

        while(sys_start.read()) wait();
    }
}