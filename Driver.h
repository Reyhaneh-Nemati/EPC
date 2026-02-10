#ifndef DRIVER_H
#define DRIVER_H

#include "definitions.h"

SC_MODULE(Driver) {
    sc_in<bool> clk;
    
    // Handshake signals
    sc_out<bool> sys_start;
    sc_in<bool>  done; // Input from CPU saying "Test Finished"
    
    // Config outputs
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
        cfg_minimize_mode.write(true);
        cfg_bound_low.write(-100.0);
        cfg_bound_high.write(100.0);
        cfg_dims.write(4);
        cfg_func.write(FUNC_SPHERE);
        cfg_pop_size.write(20);
        cfg_max_iter.write(100);
        cfg_target.write(0.01);
        
        // Start Test
        sys_start.write(true);
        
        // Wait for CPU to signal completion
        do { wait(); } while(!done.read());
        
        // Handshake: Drop start signal
        sys_start.write(false);
        
        // Wait for CPU to reset
        do { wait(); } while(done.read());
        
        wait(100);

        // ============================================================
        // TEST 2: Rosenbrock - Minimize, Small Bounds [-5, 5]
        // ============================================================
        std::cout << "\n[Driver] Test 2: Rosenbrock, Min-Mode, Bounds[-5,5], 4D" << std::endl;
        cfg_minimize_mode.write(true);
        cfg_bound_low.write(-5.0);
        cfg_bound_high.write(5.0);
        cfg_dims.write(4);
        cfg_func.write(FUNC_ROSENBROCK);
        cfg_pop_size.write(20);
        cfg_max_iter.write(100);
        cfg_target.write(1.0);
        
        sys_start.write(true);
        do { wait(); } while(!done.read());
        sys_start.write(false);
        do { wait(); } while(done.read());
        wait(100);

        // ============================================================
        // TEST 3: Sphere - MAXIMIZE Mode (Unusual), Bounds [-10, 10]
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
        do { wait(); } while(!done.read());
        sys_start.write(false);
        do { wait(); } while(done.read());
        wait(100);
        
        std::cout << "\n[Driver] All Simulations Finished." << std::endl;
        sc_stop();
    }

    SC_CTOR(Driver) {
        SC_CTHREAD(drive_stimuli, clk.pos());
    }
};
#endif