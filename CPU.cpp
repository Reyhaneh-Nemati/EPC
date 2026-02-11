#include "CPU.h"
#include <iostream>
#include <algorithm>
#include <cstdlib>
#include <cmath>

void CPU::main_control() {
    monitor_iter_done.write(false);
    monitor_best_cost.write(0.0);
    sim_done.write(false);
    wait();

    while(true) {
        while(!sys_start.read()) wait();

        bool minimize = cfg_minimize_mode.read();
        double b_low   = cfg_bound_low.read();
        double b_high  = cfg_bound_high.read();
        int d_count   = cfg_dims.read();
        int f_type    = cfg_func.read(); 
        int p_size    = std::min((int)cfg_pop_size.read(), MAX_POPULATION);
        int m_iter    = cfg_max_iter.read();
        double target  = cfg_target_err.read();
        int current_pop = cfg_pop_size.read();

        hw_dims.write(d_count);
        hw_func_type.write(f_type);
        hw_bound_low.write(b_low);
        hw_bound_high.write(b_high);

        dimension_indices.resize(d_count);
        for(int i=0; i<d_count; i++) dimension_indices[i] = i;

        for(int i=0; i < p_size; i++) {population[i].initialize_random(d_count, b_low, b_high);
        /*
            printf("  P[%2d]: ", i);
            for(int d=0; d < d_count; d++) {
                printf("%8.2f ", population[i].position[d]);
            }
            printf("\n");*/
        }

        if (minimize) global_best.cost = 1.0e20; else global_best.cost = -1.0e20;

        double current_mu = PARAMS_START_MU;
        double current_mut = PARAMS_START_MUT;
        double last_best_cost = global_best.cost;
        int stagnation_counter = 0;

        for(int iter=0; iter < m_iter; iter++) {
            //std::cout << "[CPU] Starting Iteration: " << iter << std::endl;

            hw_param_mu.write(current_mu);
            hw_param_mut.write(current_mut);

            for (int i = d_count - 1; i > 0; i--) {
                int j = rand() % (i + 1);
                std::swap(dimension_indices[i], dimension_indices[j]);
            }
            this->active_pop_size = p_size;
            this->active_dims = d_count;
            this->received_count = 0;
            if (iter > 0) population[0] = global_best;

            produce_start_event.notify();
            wait(consume_done_event); 

            monitor_best_cost.write(global_best.cost);
            double tol = (f_type == FUNC_SPHERE) ? 1e-7 : 1e-4;
            if (std::abs(global_best.cost - last_best_cost) < tol) {
                stagnation_counter++;
            } else {
                stagnation_counter = 0;
                last_best_cost = global_best.cost;
            }

            bool stop = false;
            if (minimize) { if (global_best.cost <= target) stop = true; }
            else          { if (global_best.cost >= target) stop = true; }

            if (stop && iter > 10) {
                monitor_iter_done.write(true); wait(); monitor_iter_done.write(false);
                std::cout << "[CPU] Goal Reached! Iter: " << iter << " Cost: " << global_best.cost << std::endl;
                break;
            }
            if(f_type == FUNC_SPHERE){
                current_mu *= 0.989; 
                current_mut *= 0.989; 
            }
            else{
                if(current_pop < 80){
                    current_mu *= 0.989; 
                    current_mut *= 0.989;
                }
                else{
                    double progress = (double)iter / (double)m_iter;
                    current_mut = 0.5 * (1.0 - progress); 
                    current_mu  = 0.05 * (1.0 - progress);
                }
            }
            

            monitor_iter_done.write(true); wait(); monitor_iter_done.write(false);
        }

        sim_done.write(true); 
        while(sys_start.read()) wait();
        sim_done.write(false); 
    }
}

void CPU::producer_logic() {
    hw_out_valid.write(false); 
    while(true) {
        wait(produce_start_event);
        for(int i=0; i < active_pop_size; i++) {
            for(int d=0; d < active_dims; d++) {
                while(!hw_in_ready.read()) wait(); 
                int shuffled_idx = dimension_indices[d]; 
                hw_current_pos[d].write(population[i].position[shuffled_idx]);

                hw_best_pos[d].write(global_best.position[shuffled_idx]);
            }
            hw_rand.write((double)rand() / (double)RAND_MAX);
            hw_out_valid.write(true);
            do { wait(); } while(!hw_in_ready.read());
            hw_out_valid.write(false);
            
        }
    }
}

void CPU::consumer_logic() {
    hw_out_ready.write(false);
    while(true) {
        hw_out_ready.write(true);
        do { wait(); } while(!hw_in_valid.read());
        hw_out_ready.write(false);
        int idx = received_count; 
        bool min_mode = cfg_minimize_mode.read();
        double c_cost = hw_res_val.read();
        population[idx].cost = c_cost;
        for(int d=0; d < active_dims; d++) {
            int original_idx = dimension_indices[d];
            population[idx].position[original_idx] = hw_res_pos[d].read();
        }
        if (min_mode) {
            if (c_cost < global_best.cost) global_best = population[idx];
        } else {
            if (c_cost > global_best.cost) global_best = population[idx];
        }
        received_count++;
        if (received_count >= active_pop_size) {
            consume_done_event.notify();
        }
        wait();
    }
}