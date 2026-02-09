#ifndef MONITOR_H
#define MONITOR_H

#include "definitions.h"
#include <iostream>

SC_MODULE(Monitor) {
    sc_in<bool> clk;
    sc_in<bool> sys_start; 
    sc_in<float> best_cost;
    sc_in<bool> iter_done;

    int iter_count;

    void monitor_process() {
        iter_count = 0;
        wait();

        while(true) {
            if (sys_start.read() == false) {
                if (iter_count > 0) {
                     // std::cout << "[Monitor] Test Finished / Resetting..." << std::endl;
                }
                iter_count = 0;
                wait();
                continue;
            }

            wait();
            
            if (iter_done.read() == true) {
                iter_count++;
                std::cout << "[Monitor] Iter: " << iter_count 
                          << " | Best Cost: " << best_cost.read() << std::endl;
            }
        }
    }

    SC_CTOR(Monitor) {
        SC_CTHREAD(monitor_process, clk.pos());
        iter_count = 0;
    }
};
#endif 