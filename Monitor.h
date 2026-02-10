#ifndef MONITOR_H
#define MONITOR_H

#include "definitions.h"
#include <iostream>
#include <iomanip>
#include <string>

SC_MODULE(Monitor) {
    // --- Control Signals ---
    sc_in<bool> clk;
    sc_in<bool> sys_start;
    sc_in<bool> iter_done;

    // --- Data to Monitor ---
    sc_in<float> best_cost;
    sc_in<float> current_mu;
    sc_in<float> current_mut;

    // --- Config Inputs (For Header Info) ---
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
            // اگر سیستم متوقف است، متغیرها را ریست کن
            if (sys_start.read() == false) {
                iter_count = 0;
                header_printed = false;
                wait();
                continue;
            }

            // --- چاپ هدر فقط در اولین لحظه شروع تست ---
            if (!header_printed) {
                print_header();
                header_printed = true;
            }

            wait();
            
            // --- چاپ لاگ در پایان هر دور ---
            if (iter_done.read() == true) {
                iter_count++;
                
                // فرمت‌دهی دقیق و تراز شده با خط‌تیره‌های هدر
                std::cout << "| " << std::setw(4) << iter_count << " "   // 1+4+1 = 6 chars (Matches header)
                          << "| " << std::scientific << std::setprecision(4) 
                          << std::setw(14) << best_cost.read() << " "    // 1+14+1 = 16 chars (Updated to Match header)
                          << "| " << std::fixed << std::setprecision(4) 
                          << std::setw(7)  << current_mu.read() << " "   // 1+7+1 = 9 chars (Matches header)
                          << "| " << std::fixed << std::setprecision(4) 
                          << std::setw(7)  << current_mut.read() << " |" // 1+7+1+1 = 10 chars (Matches header end)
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
        // تنظیم دقیق فاصله‌ها برای اطلاعات هدر
        std::cout << "| Function : " << std::setw(12) << std::left << func_name 
                  << " | Dims : " << std::setw(4) << std::right << cfg_dims.read() 
                  << " | Pop : " << std::setw(4) << cfg_pop.read() << " |" << std::endl;
        std::cout << "| Mode     : " << std::setw(12) << std::left << mode 
                  << " | MaxIt: " << std::setw(4) << std::right << cfg_iter.read() << "        |" << std::endl;
        
        // خط جداکننده اصلی
        std::cout << "+------+----------------+---------+---------+" << std::endl;
        // تیتر ستون‌ها (فاصله‌ها دقیقاً تنظیم شده‌اند)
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