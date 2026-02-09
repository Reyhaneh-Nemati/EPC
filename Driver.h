#ifndef DRIVER_H
#define DRIVER_H

#include "definitions.h"

SC_MODULE(Driver) {
    sc_in<bool> clk;
    
    sc_out<bool> sys_start;
    sc_out<int> cfg_dims;
    sc_out<int> cfg_func;
    sc_out<int> cfg_pop_size;

    void drive_stimuli() {
        sys_start.write(false);
        wait(20);

        // --- Test 1 ---
        std::cout << "\n[Driver] Test 1: Sphere, 4D, Pop=5" << std::endl;
        cfg_dims.write(4);
        cfg_func.write(FUNC_SPHERE);
        cfg_pop_size.write(5);
        
        sys_start.write(true);
        // زمان صبر تخمینی: (تعداد تکرار * تعداد جمعیت * سیکل‌های تقریبی هر پنگوئن)
        wait(MAX_ITERATIONS * 5 * 50); 
        sys_start.write(false); // پایان تست 1

        wait(100); // فاصله بین تست‌ها (مانیتور اینجا ریست می‌شود)

        // --- Test 2 ---
        std::cout << "\n[Driver] Test 2: Rosenbrock, 4D, Pop=10" << std::endl;
        cfg_dims.write(4);
        cfg_func.write(FUNC_ROSENBROCK);
        cfg_pop_size.write(10); // جمعیت بیشتر
        
        sys_start.write(true);
        wait(MAX_ITERATIONS * 10 * 100); // زمان بیشتر برای جمعیت بیشتر و تابع سنگین‌تر
        sys_start.write(false);

        wait(100);
        
        std::cout << "\n[Driver] Simulation Finished." << std::endl;
        sc_stop();
    }

    SC_CTOR(Driver) {
        SC_CTHREAD(drive_stimuli, clk.pos());
    }
};
#endif