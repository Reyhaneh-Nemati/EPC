#ifndef DRIVER_H
#define DRIVER_H

#include "definitions.h"
#include <iostream>

SC_MODULE(Driver) {
    // --- Ports ---
    sc_in<bool> clk;
    sc_in<bool> done; 
    
    // Master Reset Control
    sc_out<bool> rst_out; 

    // --- Output Config Ports ---
    sc_out<bool> sys_start;
    sc_out<bool> cfg_minimize_mode;
    sc_out<float> cfg_bound_low;
    sc_out<float> cfg_bound_high;
    sc_out<int>  cfg_dims;
    sc_out<int>  cfg_func;
    sc_out<int>  cfg_pop_size;
    sc_out<int>  cfg_max_iter;
    sc_out<float> cfg_target;

    // Helper function for Reset
    void perform_reset() {
        std::cout << "   >>> [Driver] System Reset..." << std::endl;
        rst_out.write(true);
        wait(20);
        rst_out.write(false);
        wait(20);
    }

    void drive_stimuli() {
        // Initial Reset
        sys_start.write(false);
        perform_reset();

        // ============================================================
        // TEST 1: The "Warm-up" (Sphere 2D)
        // هدف: بررسی سلامت اولیه سیستم. باید بسیار سریع همگرا شود.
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
        // هدف: بررسی عملکرد در ابعاد بالا. آیا در فضای ۲۰ بعدی گم می‌شود؟
        // ============================================================
        std::cout << "\n========================================" << std::endl;
        std::cout << "[Driver] TEST 2: Sphere 20D (High Dimensions)" << std::endl;
        std::cout << "   Dims: 20 | Pop: 40 | Bounds: [-50, 50]" << std::endl;
        cfg_minimize_mode.write(true);
        cfg_bound_low.write(-50.0); cfg_bound_high.write(50.0);
        cfg_dims.write(20); 
        cfg_func.write(FUNC_SPHERE); 
        cfg_pop_size.write(40); 
        cfg_max_iter.write(600); 
        cfg_target.write(0.00001); 
        
        sys_start.write(true);
        do { wait(); } while(!done.read());
        sys_start.write(false);
        std::cout << "[Driver] Test 2 Finished." << std::endl;

        perform_reset();

        // ============================================================
        // TEST 3: The Classic Valley (Rosenbrock 2D)
        // هدف: معروفترین تست بهینه‌سازی. خروج از دره موزی شکل.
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
        // TEST 4: The Stress Test (Rosenbrock 10D)
        // هدف: تست شوک و فرار از مینیمم محلی در ابعاد متوسط/بالا. (بسیار سخت)
        // ============================================================
        /*std::cout << "\n========================================" << std::endl;
        std::cout << "[Driver] TEST 4: Rosenbrock 10D (Hard Mode)" << std::endl;
        std::cout << "   Dims: 10 | Pop: 50 | Bounds: [-5, 5] | Iter: 1000" << std::endl;
        
        cfg_bound_low.write(-5.0); cfg_bound_high.write(5.0);
        cfg_dims.write(10); 
        cfg_func.write(FUNC_ROSENBROCK); 
        cfg_pop_size.write(50); // جمعیت حداکثر
        cfg_max_iter.write(1000); // زمان بیشتر
        cfg_target.write(0.0000001); 
        
        sys_start.write(true);
        do { wait(); } while(!done.read());
        sys_start.write(false);
        std::cout << "[Driver] Test 4 Finished." << std::endl;

        perform_reset();*/

        // ============================================================
        // TEST 5: Low Resources (Sphere 5D, Small Pop)
        // هدف: آیا با جمعیت کم (۵ پنگوئن) هم می‌توان به جواب رسید؟
        // ============================================================
       /* std::cout << "\n========================================" << std::endl;
        std::cout << "[Driver] TEST 5: Sphere 5D (Low Resources)" << std::endl;
        std::cout << "   Dims: 5 | Pop: 5 | Bounds: [-100, 100]" << std::endl;
        
        cfg_bound_low.write(-100.0); cfg_bound_high.write(100.0);
        cfg_dims.write(5); 
        cfg_func.write(FUNC_SPHERE); 
        cfg_pop_size.write(5); 
        cfg_max_iter.write(500); 
        cfg_target.write(0.0000001); 
        
        sys_start.write(true);
        do { wait(); } while(!done.read());
        sys_start.write(false);
        std::cout << "[Driver] Test 5 Finished." << std::endl;*/

        std::cout << "\n[Driver] >>> ALL TESTS COMPLETED SUCCESSFULLY <<<" << std::endl;
        sc_stop();
    }

    SC_CTOR(Driver) {
        SC_CTHREAD(drive_stimuli, clk.pos());
    }
};
#endif