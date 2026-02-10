#include "CPU.h"
#include <iostream>
#include <algorithm>
#include <cstdlib>

void CPU::main_control() {
    // INITIALIZATION: Only drive signals NOT owned by producer/consumer
    monitor_iter_done.write(false);
    monitor_best_cost.write(0.0);
    sim_done.write(false);
    wait();

    while(true) {
        // 1. Wait for Driver signal
        while(!sys_start.read()) wait();

        // 2. Fetch Config from input ports
        bool minimize = cfg_minimize_mode.read();
        float b_low   = cfg_bound_low.read();
        float b_high  = cfg_bound_high.read();
        int d_count   = cfg_dims.read();
        int f_type    = cfg_func.read();
        int p_size    = std::min((int)cfg_pop_size.read(), MAX_POPULATION);
        int m_iter    = cfg_max_iter.read();
        float target  = cfg_target_err.read();

        // Sync basic info to HW ports (main_control owns these parameters)
        hw_dims.write(d_count);
        hw_func_type.write(f_type);
        hw_bound_low.write(b_low);
        hw_bound_high.write(b_high);

        // 3. Initialize Population
        for(int i=0; i < p_size; i++) {
            population[i].initialize_random(d_count, b_low, b_high);
        }

        if (minimize) global_best.cost = 1.0e9f;
        else          global_best.cost = -1.0e9f;

        // 4. Main Evolution Loop
        for(int iter=0; iter < m_iter; iter++) {
            
            float progress = (float)iter / (float)(m_iter - 1);
            float mu_current = PARAMS_START - progress * (PARAMS_START - PARAMS_END);
            
            hw_param_mu.write(mu_current);
            hw_param_mut.write(mu_current);

            this->active_pop_size = p_size;
            this->active_dims = d_count;
            this->received_count = 0;

            // Trigger Hardware Streaming
            produce_start_event.notify();
            
            // Wait for Consumer Thread to catch all penguins
            wait(consume_done_event); 

            // Update Monitor
            monitor_best_cost.write(global_best.cost);

            // Check Termination
            bool stop = false;
            if (minimize) { if (global_best.cost <= target) stop = true; }
            else          { if (global_best.cost >= target) stop = true; }

            if (stop && iter > 2) {
                std::cout << "[CPU] Goal Reached! Iter: " << iter << " Cost: " << global_best.cost << std::endl;
                break;
            }

            monitor_iter_done.write(true);
            wait();
            monitor_iter_done.write(false);
        }

        sim_done.write(true); 
        while(sys_start.read()) wait();
        sim_done.write(false); 
    }
}

void CPU::producer_logic() {
    // Producer thread owns hw_out_valid and data ports
    hw_out_valid.write(false); 

    while(true) {
        wait(produce_start_event);

        for(int i=0; i < active_pop_size; i++) {
            while(!hw_in_ready.read()) wait();

            for(int d=0; d < active_dims; d++) {
                hw_current_pos[d].write(population[i].position[d]);
                hw_best_pos[d].write(global_best.position[d]);
            }
            
            hw_rand.write((float)rand() / (float)RAND_MAX);

            hw_out_valid.write(true);
            wait(); 
            hw_out_valid.write(false);
            wait(); 
        }
    }
}

void CPU::consumer_logic() {
    // Consumer thread owns hw_out_ready
    hw_out_ready.write(false);

    while(true) {
        if (hw_in_valid.read()) {
            hw_out_ready.write(true); 

            int idx = received_count; 
            bool min_mode = cfg_minimize_mode.read();
            
            float c_cost = hw_res_val.read();
            population[idx].cost = c_cost;
            for(int d=0; d < active_dims; d++) {
                population[idx].position[d] = hw_res_pos[d].read();
            }

            if (min_mode) {
                if (c_cost < global_best.cost) global_best = population[idx];
            } else {
                if (c_cost > global_best.cost) global_best = population[idx];
            }

            received_count++;
            wait();
            hw_out_ready.write(false);

            if (received_count >= active_pop_size) {
                consume_done_event.notify();
            }
        }
        wait(); 
    }
}