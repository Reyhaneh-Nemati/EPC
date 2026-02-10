#ifndef DRIVER_H
#define DRIVER_H

#include "definitions.h"

SC_MODULE(Driver) {
    sc_in<bool> clk;
    
    // Outputs to Top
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
        // TEST 1: Sphere (Long Run)
        // Aim: Extremely low cost (near zero)
        // ============================================================
        std::cout << "\n[Driver] Test 1: Sphere, 4D, Pop=20, Bounds[-100,100], Iter=1000" << std::endl;
        cfg_minimize_mode.write(true);
        cfg_bound_low.write(-100.0); 
        cfg_bound_high.write(100.0);
        cfg_dims.write(4); 
        cfg_func.write(FUNC_SPHERE); 
        cfg_pop_size.write(20);
        
        // *** Increased to 1000 ***
        cfg_max_iter.write(1000); 
        cfg_target.write(0.000001); 
        
        sys_start.write(true);
        // Wait time calculation: 1000 iter * 20 pop * ~60 cycles
        wait(1000 * 20 * 60); 
        sys_start.write(false);
        wait(100);

        // ============================================================
        // TEST 2: Rosenbrock (Long Run)
        // Aim: To see if it can escape the local optimum around 270-280
        // ============================================================
        /*std::cout << "\n[Driver] Test 2: Rosenbrock, 4D, Pop=20, Bounds[-5,5], Iter=1000" << std::endl;
        cfg_minimize_mode.write(true);
        cfg_bound_low.write(-5.0); 
        cfg_bound_high.write(5.0);
        cfg_dims.write(4); 
        cfg_func.write(FUNC_ROSENBROCK); 
        cfg_pop_size.write(20);
        
        // *** Increased to 1000 ***
        cfg_max_iter.write(1000); 
        cfg_target.write(0.1); 
        
        sys_start.write(true);
        // Wait time calculation: Rosenbrock is heavier (multiply by 120)
        wait(1000 * 20 * 120);
        sys_start.write(false);
        wait(100);*/

        std::cout << "\n[Driver] All Simulations Finished." << std::endl;
        sc_stop();
    }

    SC_CTOR(Driver) {
        SC_CTHREAD(drive_stimuli, clk.pos());
    }
};
#endif