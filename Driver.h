#ifndef DRIVER_H
#define DRIVER_H

#include "definitions.h"
#include <iostream>

SC_MODULE(Driver) {
    sc_in<bool> clk;
    sc_in<bool> done; 

    sc_out<bool> rst_out; 
    sc_out<bool> sys_start;
    sc_out<bool> cfg_minimize_mode;
    sc_out<double> cfg_bound_low;
    sc_out<double> cfg_bound_high;
    sc_out<int>  cfg_dims;
    sc_out<int>  cfg_func;
    sc_out<int>  cfg_pop_size;
    sc_out<int>  cfg_max_iter;
    sc_out<double> cfg_target;

    void perform_reset() {
        std::cout << "   >>> [Driver] System Reset..." << std::endl;
        rst_out.write(true);
        wait(20);
        rst_out.write(false);
        wait(20);
    }

    void drive_stimuli() {
        sys_start.write(false);
        perform_reset();

        // ============================================================
        // TEST 1: (Sphere 2D)
        // ============================================================
        /*std::cout << "\n========================================" << std::endl;
        std::cout << "[Driver] TEST 1: Sphere 2D (Easy)" << std::endl;
        std::cout << "   Dims: 2 | Pop: 10 | Bounds: [-100, 100]" << std::endl;
        
        cfg_minimize_mode.write(true);
        cfg_bound_low.write(-100.0); cfg_bound_high.write(100.0);
        cfg_dims.write(2); 
        cfg_func.write(FUNC_SPHERE); 
        cfg_pop_size.write(10); 
        cfg_max_iter.write(200); 
        cfg_target.write(0.000001); 
        
        sys_start.write(true);
        do { wait(); } while(!done.read());
        sys_start.write(false);
        std::cout << "[Driver] Test 1 Finished." << std::endl;
        
        perform_reset();*/

        // ============================================================
        // TEST 2: High Dimensionality (Sphere 20D)
        // ============================================================
        // std::cout << "\n========================================" << std::endl;
        // std::cout << "[Driver] TEST 2: Sphere 20D (High Dimensions)" << std::endl;
        // std::cout << "   Dims: 20 | Pop: 40 | Bounds: [-50, 50]" << std::endl;
        // cfg_minimize_mode.write(true);
        // cfg_bound_low.write(-50.0); cfg_bound_high.write(50.0);
        // cfg_dims.write(20); 
        // cfg_func.write(FUNC_SPHERE); 
        // cfg_pop_size.write(40); 
        // cfg_max_iter.write(15000); 
        // cfg_target.write(1.0e-50); 
        
        // sys_start.write(true);
        // do { wait(); } while(!done.read());
        // sys_start.write(false);
        // std::cout << "[Driver] Test 2 Finished." << std::endl;

        // perform_reset();

        // ============================================================
        // TEST 3: The Classic Valley (Rosenbrock 2D)
        // ============================================================
        /*std::cout << "\n========================================" << std::endl;
        std::cout << "[Driver] TEST 3: Rosenbrock 2D (Classic Valley)" << std::endl;
        std::cout << "   Dims: 2 | Pop: 20 | Bounds: [-10, 10]" << std::endl;
        
        cfg_bound_low.write(-10.0); cfg_bound_high.write(10.0);
        cfg_dims.write(2); 
        cfg_func.write(FUNC_ROSENBROCK); 
        cfg_pop_size.write(20);
        cfg_max_iter.write(500); 
        cfg_target.write(0.00001); 
        
        sys_start.write(true);
        do { wait(); } while(!done.read());
        sys_start.write(false);
        std::cout << "[Driver] Test 3 Finished." << std::endl;

        perform_reset();*/

        // ============================================================
        // TEST 4: Rosenbrock 10D (Optimization Mode)
        // ============================================================
        /*std::cout << "\n========================================" << std::endl;
        std::cout << "[Driver] TEST 4: Rosenbrock 10D (Hard Mode)" << std::endl;
        std::cout << "   Dims: 10 | Pop: 100 | Bounds: [-10, 10] | Iter: 20000" << std::endl;
        
        cfg_minimize_mode.write(true);
        cfg_bound_low.write(-10.0); cfg_bound_high.write(10.0);
        cfg_dims.write(10); 
        cfg_func.write(FUNC_ROSENBROCK); 
        cfg_pop_size.write(100); 
        
        cfg_max_iter.write(15000); 
        cfg_target.write(1.0e-50); 
        
        sys_start.write(true);
        do { wait(); } while(!done.read());
        sys_start.write(false);
        std::cout << "[Driver] Test 4 Finished." << std::endl;

        perform_reset();*/
        // ============================================================
        // TEST 5: Sphere Maximization (The "Run Away" Test)
        // ============================================================
        
        /*std::cout << "\n========================================" << std::endl;
        std::cout << "[Driver] TEST 5: Sphere MAXIMIZATION Mode" << std::endl;
        std::cout << "   Dims: 5 | Pop: 50 | Bounds: [-10, 10]" << std::endl;
        //std::cout << "   Target: > 495.0 (Theoretical Max: 500.0)" << std::endl;

        cfg_minimize_mode.write(false); 
        cfg_func.write(FUNC_SPHERE);
        cfg_dims.write(5); 
        cfg_bound_low.write(-1000.0); 
        cfg_bound_high.write(1000.0);
        
        cfg_pop_size.write(50);
        cfg_max_iter.write(100); 
        cfg_target.write(1000); 

        sys_start.write(true);
        do { wait(); } while(!done.read());
        sys_start.write(false);
        
        std::cout << "[Driver] Test 5 Finished." << std::endl;
        perform_reset();*/

        // ============================================================
        // TEST 10: Rosenbrock MAXIMIZATION (Climbing the Walls)
        // ============================================================
        
        /*std::cout << "\n========================================" << std::endl;
        std::cout << "[Driver] TEST 10: Rosenbrock MAXIMIZATION" << std::endl;
        std::cout << "   Dims: 5 | Pop: 50 | Bounds: [-5, 5] | Iter: 1000" << std::endl;
        
        cfg_minimize_mode.write(false); 
        cfg_func.write(FUNC_ROSENBROCK);
        
        cfg_dims.write(5); 
        cfg_pop_size.write(50);
        
        cfg_bound_low.write(-20); 
        cfg_bound_high.write(20);
        
        cfg_max_iter.write(100); 
        
        cfg_target.write(1.0e+09); 
        
        sys_start.write(true);
        do { wait(); } while(!done.read());
        sys_start.write(false);
        std::cout << "[Driver] Test 10 Finished." << std::endl;
        perform_reset();*/
        // ============================================================
        // TEST 8: Sphere MAXIMIZATION (Heavy Load)
        // ============================================================
        
        /*td::cout << "\n========================================" << std::endl;
        std::cout << "[Driver] TEST 8: Sphere MAXIMIZATION (30D / High Pop)" << std::endl;
        std::cout << "   Dims: 30 | Pop: 100 | Bounds: [-100, 100]" << std::endl;
        std::cout << "   Target: > 299000.0 (Theoretical Max: 300,000)" << std::endl;

        cfg_minimize_mode.write(false);
        cfg_func.write(FUNC_SPHERE);
        
        cfg_dims.write(30); 
        cfg_pop_size.write(100); 
        
        cfg_bound_low.write(-100.0); 
        cfg_bound_high.write(100.0);
        
        cfg_max_iter.write(500);
        cfg_target.write(299000.0); 
        
        sys_start.write(true);
        do { wait(); } while(!done.read());
        sys_start.write(false);
        std::cout << "[Driver] Test 8 Finished." << std::endl;
        perform_reset();*/
        // ============================================================
        // TEST 6: Low Resources (Sphere 5D, Small Pop)
        // ============================================================
        std::cout << "\n========================================" << std::endl;
        std::cout << "[Driver] TEST 6: Sphere 5D (Low Resources)" << std::endl;
        std::cout << "   Dims: 5 | Pop: 5 | Bounds: [-100, 100]" << std::endl;
        cfg_minimize_mode.write(true);
        cfg_bound_low.write(-100.0); cfg_bound_high.write(100.0);
        cfg_dims.write(5); 
        cfg_func.write(FUNC_SPHERE); 
        cfg_pop_size.write(5); 
        cfg_max_iter.write(10000); 
        cfg_target.write(1.0e-50); 
        
        sys_start.write(true);
        do { wait(); } while(!done.read());
        sys_start.write(false);
        std::cout << "[Driver] Test 6 Finished." << std::endl;
        perform_reset();


        // ============================================================
        // TEST 11: Rosenbrock 5D (Small Population Test)
        // ============================================================
        
        /*std::cout << "\n========================================" << std::endl;
        std::cout << "[Driver] TEST 11: Rosenbrock Small Pop (5D / 20Pop)" << std::endl;
        std::cout << "   Dims: 5 | Pop: 20 | Bounds: [-5, 5] | Iter: 5000" << std::endl;
        
        cfg_minimize_mode.write(true); 
        cfg_func.write(FUNC_ROSENBROCK);
        
        cfg_dims.write(5); 
        cfg_pop_size.write(20);
        
        cfg_bound_low.write(-5.0); 
        cfg_bound_high.write(5.0);
        
        cfg_max_iter.write(1000); 
        cfg_target.write(1.0e-5);
        
        sys_start.write(true);
        do { wait(); } while(!done.read());
        sys_start.write(false);
        
        std::cout << "[Driver] Test 11 Finished." << std::endl;
        perform_reset();*/

        std::cout << "\n[Driver] >>> ALL TESTS COMPLETED SUCCESSFULLY <<<" << std::endl;
        sc_stop();
    }

    SC_CTOR(Driver) {
        SC_CTHREAD(drive_stimuli, clk.pos());
    }
};
#endif