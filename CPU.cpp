#include "CPU.h"
#include <algorithm>
#include <cstdlib>
#include <cmath>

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
        
        dimension_indices.resize(dims);
        for(int i=0; i<dims; i++) dimension_indices[i] = i;

        hw_dims.write(dims);
        hw_func_type.write(f_type);
        hw_bound_low.write(bound_l);
        hw_bound_high.write(bound_h);

        for(int i=0; i < pop_size; i++) population[i].initialize_random(dims, bound_l, bound_h);

        if (minimize) global_best.cost = 1.0e20; else global_best.cost = -1.0e20;

        float current_mu = PARAMS_START_MU;
        float current_mut = PARAMS_START_MUT;

        // متغیرهای تشخیص رکود
        float last_best_cost = global_best.cost;
        int stagnation_counter = 0;

        for(int iter=0; iter < max_iter; iter++) {
            
            // *** اعمال شوک در صورت رکود ***
            if (stagnation_counter > 40) { // اگر 40 دور ثابت ماند
                // شوک: افزایش ناگهانی قدرت جهش
                current_mut = 0.2f; 
                // شوک: افزایش کمی قدرت جذب
                current_mu = 0.1f;
                stagnation_counter = 0; // ریست شمارنده
                // نکته: در لاگ خواهید دید که بعد از شوک، کاست ممکن است کمی بپرد ولی بعد شدیداً کم می‌شود
            }

            hw_param_mu.write(current_mu);
            hw_param_mut.write(current_mut);

            if (iter > 0) population[0] = global_best;

            // --- Calc Cost ---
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
                    if (current_cost < global_best.cost) global_best = population[i];
                } else {
                    if (current_cost > global_best.cost) global_best = population[i];
                }
            }
            monitor_best_cost.write(global_best.cost);

            // *** آپدیت وضعیت رکود ***
            if (std::abs(global_best.cost - last_best_cost) < 1e-4) {
                stagnation_counter++;
            } else {
                stagnation_counter = 0;
                last_best_cost = global_best.cost;
            }

            // --- Stop Check ---
            bool stop_condition = false;
            if (minimize && global_best.cost <= target_val) stop_condition = true;
            if (!minimize && global_best.cost >= target_val) stop_condition = true;
            if (stop_condition && iter > 10) {
                monitor_iter_done.write(true); wait(); monitor_iter_done.write(false);
                std::cout << "[CPU] Target Reached! Iter: " << iter+1 << " | Value: " << global_best.cost << std::endl;
                break;
            }

            // --- Shuffle ---
            for (int i = dims - 1; i > 0; i--) {
                int j = rand() % (i + 1);
                std::swap(dimension_indices[i], dimension_indices[j]);
            }

            // --- Movement ---
            hw_mode.write(OP_UPDATE_POS);
            for(int i=0; i < pop_size; i++) {
                if (i == 0 && iter > 0) continue;

                for(int d=0; d<dims; d++) {
                    int original_idx = dimension_indices[d];
                    hw_current_pos[d].write(population[i].position[original_idx]);
                    hw_best_pos[d].write(global_best.position[original_idx]);
                }
                
                float rnd = static_cast<float>(rand()) / static_cast<float>(RAND_MAX);
                hw_rand.write(rnd);
                
                hw_start.write(true);
                do { wait(); } while(!hw_done.read());
                
                for(int d=0; d<dims; d++) {
                    int original_idx = dimension_indices[d];
                    population[i].position[original_idx] = hw_res_pos[d].read();
                }
                
                hw_start.write(false);
                wait();
            }

            // --- Geometric Decay (آهسته) ---
            current_mu *= 0.995f;
            current_mut *= 0.99f; 

            monitor_iter_done.write(true); wait(); monitor_iter_done.write(false);
        }
        while(sys_start.read()) wait();
    }
}