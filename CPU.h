#ifndef CPU_H
#define CPU_H

#include "definitions.h"
#include "Penguin.h"

SC_MODULE(CPU) {
    sc_in<bool> clk;
    sc_in<bool> rst;

    sc_in<bool> sys_start;
    
    sc_in<bool> cfg_minimize_mode; 
    sc_in<float> cfg_bound_low;    
    sc_in<float> cfg_bound_high; 

    sc_in<int> cfg_dims;
    sc_in<int> cfg_func;
    sc_in<int> cfg_pop_size;
    sc_in<int> cfg_max_iter;
    sc_in<float> cfg_target_err; 

    sc_out<bool> hw_start;
    sc_in<bool> hw_done;
    sc_out<int> hw_dims;
    sc_out<int> hw_mode;
    sc_out<int> hw_func_type;
    sc_out<float> hw_rand;

    sc_out<float> hw_param_mu;
    sc_out<float> hw_param_mut;
    
    // خروجی حدود به سخت‌افزار
    sc_out<float> hw_bound_low;
    sc_out<float> hw_bound_high;

    sc_out<float> hw_current_pos[MAX_DIMENSIONS];
    sc_out<float> hw_best_pos[MAX_DIMENSIONS];
    
    sc_in<float> hw_res_val;
    sc_in<float> hw_res_pos[MAX_DIMENSIONS];

    // Output to Monitor
    sc_out<float> monitor_best_cost;
    sc_out<bool> monitor_iter_done;

    Penguin population[MAX_POPULATION]; 
    Penguin global_best;

    void cpu_logic();

    SC_CTOR(CPU) {
        SC_CTHREAD(cpu_logic, clk.pos());
        reset_signal_is(rst, true);
    }
};
#endif