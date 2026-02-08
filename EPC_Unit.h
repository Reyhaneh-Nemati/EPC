// ==========================================
// File: EPC_Unit.h
// Description: Hardware Accelerator Declaration
// Responsible for calculating Fitness (Sphere Function)
// ==========================================

#ifndef EPC_UNIT_H
#define EPC_UNIT_H

#include "definitions.h"

SC_MODULE(EPC_Unit) {
    // --- Ports (سیم‌های ارتباطی) ---
    sc_in<bool> clk;             // ورودی کلاک
    sc_in<bool> rst;             // ورودی ریست
    sc_in<bool> start;           // سیگنال شروع عملیات از سمت نرم‌افزار
    
    // ورودی: بردار موقعیت پنگوئن (آرایه‌ای از پورت‌ها)
    sc_in<float> position_in[DIMENSIONS]; 
    
    // خروجی‌ها
    sc_out<bool> done;           // سیگنال پایان عملیات به نرم‌افزار
    sc_out<float> cost_out;      // مقدار تابع هدف محاسبه شده

    // --- Internal Variables ---
    // متغیرهای داخلی مورد نیاز برای محاسبه

    // --- Process Declaration ---
    void compute_process();      // متد اصلی پردازش

    // --- Constructor ---
    SC_CTOR(EPC_Unit) {
        // این پردازش حساس به لبه مثبت کلاک است (مدار سنکرون)
        SC_CTHREAD(compute_process, clk.pos());
        
        // ریست کردن مدار در صورت فعال شدن سیگنال rst
        reset_signal_is(rst, true); // Active high reset
    }
};

#endif // EPC_UNIT_H