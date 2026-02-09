#ifndef MONITOR_H
#define MONITOR_H

#include "definitions.h"
#include <iostream>
#include <iomanip> 

SC_MODULE(Monitor) {
    sc_in<bool> clk;
    sc_in<bool> sys_start;
    sc_in<float> best_cost;
    sc_in<bool> iter_done;

    // ورودی‌های جدید
    sc_in<float> current_mu;
    sc_in<float> current_mut;

    int iter_count;

    void monitor_process() {
        iter_count = 0;
        wait();

        while(true) {
            if (sys_start.read() == false) {
                iter_count = 0;
                wait();
                continue;
            }

            wait();
            
            if (iter_done.read() == true) {
                iter_count++;
                std::cout << "[Monitor] Iter: " << std::setw(3) << iter_count 
                          << " | Cost: " << std::setw(10) << best_cost.read()
                          << " | Mu: " << std::setprecision(3) << current_mu.read()
                          << " | Mut: " << std::setprecision(3) << current_mut.read()
                          << std::endl;
            }
        }
    }

    SC_CTOR(Monitor) {
        SC_CTHREAD(monitor_process, clk.pos());
        iter_count = 0;
    }
};
#endif