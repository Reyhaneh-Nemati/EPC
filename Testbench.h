// ==========================================
// File: Testbench.h
// Description: Software Module (CPU)
// ==========================================

#ifndef TESTBENCH_H
#define TESTBENCH_H

#include <systemc.h>
#include "definitions.h"
#include "Penguin.h"  // اضافه شدن کلاس پنگوئن در اینجا (فقط در نرم‌افزار)

SC_MODULE(Testbench) {
    // --- Ports (اتصال به سخت‌افزار) ---
    sc_in<bool> clk;
    sc_in<bool> rst;
    
    // خروجی به سمت سخت‌افزار (فرمان‌ها)
    sc_out<bool> start;
    sc_out<float> position_out[DIMENSIONS]; // ارسال مختصات به سخت‌افزار
    
    // ورودی از سمت سخت‌افزار (نتایج)
    sc_in<bool> done;
    sc_in<float> cost_in;

    // --- Internal Data (حافظه نرم‌افزار) ---
    Penguin population[POPULATION_SIZE]; // جمعیت پنگوئن‌ها
    Penguin global_best_penguin;         // بهترین جواب پیدا شده

    // --- Main Process ---
    void software_process(); // منطق اصلی الگوریتم

    SC_CTOR(Testbench) {
        SC_CTHREAD(software_process, clk.pos());
        reset_signal_is(rst, true);
    }
};

#endif // TESTBENCH_H