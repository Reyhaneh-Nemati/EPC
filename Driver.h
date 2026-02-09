#ifndef DRIVER_H
#define DRIVER_H

#include "definitions.h"

SC_MODULE(Driver) {
    sc_in<bool> clk;
    
    sc_out<bool> sys_start;
    sc_out<int> cfg_dims;
    sc_out<int> cfg_func;
    sc_out<int> cfg_pop_size;
    
    sc_out<int> cfg_max_iter;
    sc_out<float> cfg_target_err;

    void drive_stimuli() {
        sys_start.write(false);
        wait(20);

        std::cout << "\n[Driver] Test 1: Sphere, 4D, Pop=5 (Target: 0.01)" << std::endl;
        cfg_dims.write(4);
        cfg_func.write(FUNC_SPHERE);
        cfg_pop_size.write(5);
        cfg_max_iter.write(100);
        cfg_target_err.write(0.01);
        
        sys_start.write(true);
        wait(100 * 5 * 60); 
        sys_start.write(false);
        wait(100);

        std::cout << "\n[Driver] Test 2: Rosenbrock, 4D, Pop=20 (Target: 3.5)" << std::endl;
        cfg_dims.write(4);
        cfg_func.write(FUNC_ROSENBROCK);
        cfg_pop_size.write(20);
        cfg_max_iter.write(200);
        cfg_target_err.write(3.5); 
        
        sys_start.write(true);
        wait(200 * 20 * 120);
        sys_start.write(false);
        wait(100);

        std::cout << "\n[Driver] Test 3: Sphere, 10D, Pop=20 (Target: 0.1)" << std::endl;
        cfg_dims.write(10); 
        cfg_func.write(FUNC_SPHERE);
        cfg_pop_size.write(20);
        cfg_max_iter.write(150);
        cfg_target_err.write(0.1);
        
        sys_start.write(true);
        wait(150 * 20 * 150); 
        sys_start.write(false);
        wait(100);

        std::cout << "\n[Driver] Test 4: Rosenbrock, 5D (Odd), Pop=30 (Target: 5.0)" << std::endl;
        cfg_dims.write(5); 
        cfg_func.write(FUNC_ROSENBROCK);
        cfg_pop_size.write(30); 
        cfg_max_iter.write(200);
        cfg_target_err.write(5.0);
        
        sys_start.write(true);
        wait(200 * 30 * 150);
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