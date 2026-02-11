#ifndef CPU_H
#define CPU_H

#include "definitions.h"
#include "Penguin.h"
#include <vector>

SC_MODULE(CPU) {
    sc_in<bool> clk;
    sc_in<bool> rst;
    sc_in<bool> sys_start; 
    sc_out<bool> sim_done; 

    sc_in<bool>  cfg_minimize_mode; 
    sc_in<double> cfg_bound_low;    
    sc_in<double> cfg_bound_high; 
    sc_in<int>   cfg_dims;
    sc_in<int>   cfg_func;
    sc_in<int>   cfg_pop_size;
    sc_in<int>   cfg_max_iter;
    sc_in<double> cfg_target_err;

    sc_out<bool> hw_out_valid; 
    sc_in<bool>  hw_in_ready;  
    sc_in<bool>  hw_in_valid;  
    sc_out<bool> hw_out_ready; 

    sc_out<double> hw_current_pos[MAX_DIMENSIONS];
    sc_out<double> hw_best_pos[MAX_DIMENSIONS];
    sc_in<double>  hw_res_pos[MAX_DIMENSIONS];
    sc_in<double>  hw_res_val;

    sc_out<int>   hw_dims, hw_func_type;
    sc_out<double> hw_param_mu, hw_param_mut;
    sc_out<double> hw_bound_low, hw_bound_high;
    sc_out<double> hw_rand;

    sc_out<double> monitor_best_cost;
    sc_out<bool>  monitor_iter_done;

    Penguin population[MAX_POPULATION];
    Penguin global_best;
    std::vector<int> dimension_indices;
    
    int active_pop_size;
    int active_dims;
    int received_count;

    sc_event produce_start_event;
    sc_event consume_done_event;

    void main_control();    
    void producer_logic();  
    void consumer_logic(); 

    SC_CTOR(CPU) {
        monitor_best_cost.bind_count(); 
        sim_done.bind_count();

        SC_THREAD(main_control);
        sensitive << clk.pos(); 

        SC_THREAD(producer_logic);
        sensitive << clk.pos(); 

        SC_THREAD(consumer_logic);
        sensitive << clk.pos(); 
    }
};
#endif