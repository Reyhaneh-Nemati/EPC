#ifndef DRIVER_H
#define DRIVER_H

#include "definitions.h"

SC_MODULE(Driver) {
    sc_in<bool> clk;
    
    sc_out<bool> sys_start;
    
    sc_out<bool> cfg_minimize_mode; 
    sc_out<float> cfg_bound_low;    
    sc_out<float> cfg_bound_high;   

    sc_out<int> cfg_dims;
    sc_out<int> cfg_func;
    sc_out<int> cfg_pop_size;
    sc_out<int> cfg_max_iter;
    sc_out<float> cfg_target;

    void drive_stimuli() {
        sys_start.write(false);
        wait(20);

        // ============================================================
        // TEST 1: Sphere - Minimize, Bounds [-100, 100]
        // ============================================================
        std::cout << "\n[Driver] Test 1: Sphere, Min-Mode, Bounds[-100,100], 4D" << std::endl;
        cfg_minimize_mode.write(true); // Minimize
        cfg_bound_low.write(-100.0);
        cfg_bound_high.write(100.0);
        
        cfg_dims.write(4);
        cfg_func.write(FUNC_SPHERE);
        cfg_pop_size.write(20);
        cfg_max_iter.write(100);
        cfg_target.write(0.01);
        
        sys_start.write(true);
        wait(100 * 20 * 60); 
        sys_start.write(false);
        wait(100);

        // ============================================================
        // TEST 2: Rosenbrock - Minimize, Small Bounds [-5, 5]
        // ============================================================
        std::cout << "\n[Driver] Test 2: Rosenbrock, Min-Mode, Bounds[-5,5], 4D" << std::endl;
        cfg_minimize_mode.write(true); // Minimize
        cfg_bound_low.write(-5.0);
        cfg_bound_high.write(5.0);
        
        cfg_dims.write(4);
        cfg_func.write(FUNC_ROSENBROCK);
        cfg_pop_size.write(20);
        cfg_max_iter.write(100);
        cfg_target.write(1.0);
        
        sys_start.write(true);
        wait(100 * 20 * 120);
        sys_start.write(false);
        wait(100);

        // ============================================================
        // TEST 3: Sphere - MAXIMIZE Mode (Just to test logic)
        // ============================================================
        std::cout << "\n[Driver] Test 3: Sphere, MAX-Mode (Unusual), Bounds[-10,10]" << std::endl;
        cfg_minimize_mode.write(false); // MAXIMIZE!
        cfg_bound_low.write(-10.0);
        cfg_bound_high.write(10.0);
        
        cfg_dims.write(4);
        cfg_func.write(FUNC_SPHERE);
        cfg_pop_size.write(20);
        cfg_max_iter.write(50);
        cfg_target.write(10000.0); 
        
        sys_start.write(true);
        wait(50 * 20 * 60);
        sys_start.write(false);
        wait(100);
        
        std::cout << "\n[Driver] All Simulations Finished." << std::endl;
        sc_stop();
    }

    SC_CTOR(Driver) {
        SC_CTHREAD(drive_stimuli, clk.pos());
    }
};
#endif