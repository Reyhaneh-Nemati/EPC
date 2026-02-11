#ifndef MONITOR_H
#define MONITOR_H

#include "definitions.h"
#include <iostream>
#include <iomanip>
#include <string>

SC_MODULE(Monitor) {
    sc_in<bool> clk;
    sc_in<bool> sys_start;
    sc_in<bool> iter_done;

    sc_in<double> best_cost;
    sc_in<double> current_mu;
    sc_in<double> current_mut;

    sc_in<int>   cfg_pop;
    sc_in<int>   cfg_dims;
    sc_in<int>   cfg_iter;
    sc_in<int>   cfg_func;
    sc_in<bool>  cfg_min_mode;

    int iter_count;
    bool header_printed;

    void monitor_process() {
        iter_count = 0;
        header_printed = false;
        wait();

        while(true) {
            if (sys_start.read() == false) {
                iter_count = 0;
                header_printed = false;
                wait();
                continue;
            }

            if (!header_printed) {
                print_header();
                header_printed = true;
            }

            wait();
            
            if (iter_done.read() == true) {
                iter_count++;
                
                std::cout << "| " << std::setw(4) << iter_count << " "  
                          << "| " << std::scientific << std::setprecision(4) 
                          << std::setw(14) << best_cost.read() << " "    
                          << "| " << std::fixed << std::setprecision(4) 
                          << std::setw(7)  << current_mu.read() << " "   
                          << "| " << std::fixed << std::setprecision(4) 
                          << std::setw(7)  << current_mut.read() << " |" 
                          << std::endl;
            }
        }
    }

    void print_header() {
        std::string func_name = (cfg_func.read() == FUNC_SPHERE) ? "Sphere" : "Rosenbrock";
        std::string mode = (cfg_min_mode.read()) ? "MINIMIZE" : "MAXIMIZE";

        std::cout << "\n+=============================================================+" << std::endl;
        std::cout << "| PPSO SIMULATION MONITOR                                     |" << std::endl;
        std::cout << "+-------------------------------------------------------------+" << std::endl;
        std::cout << "| Function : " << std::setw(12) << std::left << func_name 
                  << " | Dims : " << std::setw(4) << std::right << cfg_dims.read() 
                  << " | Pop : " << std::setw(4) << cfg_pop.read() << " |" << std::endl;
        std::cout << "| Mode     : " << std::setw(12) << std::left << mode 
                  << " | MaxIt: " << std::setw(4) << std::right << cfg_iter.read() << "        |" << std::endl;
        
        std::cout << "+------+----------------+---------+---------+" << std::endl;
        std::cout << "| Iter |      Cost      |    Mu   |   Mut   |" << std::endl;
        std::cout << "+------+----------------+---------+---------+" << std::endl;
    }

    SC_CTOR(Monitor) {
        SC_CTHREAD(monitor_process, clk.pos());
        iter_count = 0;
        header_printed = false;
    }
};
#endif