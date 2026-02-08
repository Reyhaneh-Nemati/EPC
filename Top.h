// ==========================================
// File: Top.h
// Description: The Top-level module connecting SW and HW
// ==========================================

#ifndef TOP_H
#define TOP_H

#include <systemc.h>
#include "definitions.h"
#include "Testbench.h"
#include "EPC_Unit.h"

SC_MODULE(Top) {
    // --- Signals (سیم‌های رابط) ---
    // این سیگنال‌ها جایگزین سیم‌های واقعی روی برد هستند
    sc_signal<bool> sig_start;
    sc_signal<bool> sig_done;
    sc_signal<float> sig_cost;
    
    // آرایه‌ای از سیگنال‌ها برای انتقال بردار موقعیت
    sc_signal<float> sig_position[DIMENSIONS];

    // سیگنال‌های کلاک و ریست که از main می‌آیند
    sc_in<bool> clk;
    sc_in<bool> rst;

    // --- Sub-modules (اجزای سیستم) ---
    Testbench *tb;  // نرم‌افزار (CPU)
    EPC_Unit *hw;   // سخت‌افزار (Accelerator)

    // --- Constructor ---
    SC_CTOR(Top) {
        // 1. ساختن نمونه‌ها (Instantiation)
        tb = new Testbench("TB_Instance");
        hw = new EPC_Unit("HW_Instance");

        // 2. اتصال پورت‌های Testbench به سیگنال‌ها
        tb->clk(clk);
        tb->rst(rst);
        tb->start(sig_start);
        tb->done(sig_done);
        tb->cost_in(sig_cost);

        // 3. اتصال پورت‌های EPC_Unit به سیگنال‌ها
        hw->clk(clk);
        hw->rst(rst);
        hw->start(sig_start);
        hw->done(sig_done);
        hw->cost_out(sig_cost); // خروجی سخت‌افزار به سیگنال cost می‌رود

        // 4. اتصال آرایه‌های پورت (مختصات پنگوئن)
        for (int i = 0; i < DIMENSIONS; i++) {
            tb->position_out[i](sig_position[i]); // خروجی TB به سیم
            hw->position_in[i](sig_position[i]);  // ورودی HW از همان سیم
        }
    }

    // --- Destructor (پاکسازی حافظه) ---
    ~Top() {
        delete tb;
        delete hw;
    }
};

#endif // TOP_H