#ifndef CPU_H
#define CPU_H

#include "definitions.h"
#include "Penguin.h"

SC_MODULE(CPU) {
    // --- Standard Ports ---
    sc_in<bool> clk;
    sc_in<bool> rst;
    sc_in<bool> sys_start; // From Driver
    sc_out<bool> sim_done; // To Driver

    // --- Configuration Ports (From Driver) ---
    sc_in<bool>  cfg_minimize_mode; 
    sc_in<float> cfg_bound_low;    
    sc_in<float> cfg_bound_high; 
    sc_in<int>   cfg_dims;
    sc_in<int>   cfg_func;
    sc_in<int>   cfg_pop_size;
    sc_in<int>   cfg_max_iter;
    sc_in<float> cfg_target_err;

    // --- Pipeline Handshake Interface ---
    sc_out<bool> hw_out_valid; // To S1 (Push)
    sc_in<bool>  hw_in_ready;  // From S1
    sc_in<bool>  hw_in_valid;  // From S4 (Pull)
    sc_out<bool> hw_out_ready; // To S4

    // --- Data Ports ---
    sc_out<float> hw_current_pos[MAX_DIMENSIONS];
    sc_out<float> hw_best_pos[MAX_DIMENSIONS];
    sc_in<float>  hw_res_pos[MAX_DIMENSIONS];
    sc_in<float>  hw_res_val;

    // --- Parameter & Constant Outputs to Hardware ---
    sc_out<int>   hw_dims, hw_func_type;
    sc_out<float> hw_param_mu, hw_param_mut;
    sc_out<float> hw_bound_low, hw_bound_high;
    sc_out<float> hw_rand;

    // --- Monitor Outputs ---
    sc_out<float> monitor_best_cost;
    sc_out<bool>  monitor_iter_done;

    // --- Internal State & Memory ---
    Penguin population[MAX_POPULATION];
    Penguin global_best;
    
    int active_pop_size;
    int active_dims;
    int received_count;

    sc_event produce_start_event;
    sc_event consume_done_event;

    // --- Process Methods ---
    void main_control();    // High-level iteration logic
    void producer_logic();  // Feeds S1
    void consumer_logic();  // Reads from S4

    SC_CTOR(CPU) {
        // Optional: Helps identify ports in error messages
        monitor_best_cost.bind_count(); 
        sim_done.bind_count();

        SC_THREAD(main_control);
        sensitive << clk.pos(); // <--- CRITICAL FIX: Make CPU respect the clock!

        SC_THREAD(producer_logic);
        sensitive << clk.pos(); // <--- CRITICAL FIX

        SC_THREAD(consumer_logic);
        sensitive << clk.pos(); // <--- CRITICAL FIX
    }
};
#endif