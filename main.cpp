// ==========================================
// File: main.cpp
// Description: Simulation Entry Point
// ==========================================

#include <systemc.h>
#include "Top.h"

int sc_main(int argc, char* argv[]) {
    // 1. تعریف سیگنال‌های اصلی سیستم
    sc_clock clk("SystemClock", 10, SC_NS, 0.5); // کلاک با دوره تناوب 10 نانوثانیه
    sc_signal<bool> rst;

    // 2. ساختن ماژول Top
    Top *top_module = new Top("Top_Level");

    // 3. وصل کردن کلاک و ریست به Top
    top_module->clk(clk);
    top_module->rst(rst);

    // 4. (اختیاری) ایجاد فایل Waveform برای مشاهده سیگنال‌ها در نرم‌افزار GTKWave
    sc_trace_file *tf = sc_create_vcd_trace_file("Waveform");
    sc_trace(tf, clk, "Clock");
    sc_trace(tf, rst, "Reset");
    // می‌توان سیگنال‌های داخلی Top را هم اینجا اضافه کرد

    // 5. سناریوی شروع شبیه‌سازی
    std::cout << "Starting EPC Simulation..." << std::endl;
    
    // الف) فعال کردن ریست برای 20 نانوثانیه (2 سیکل)
    rst.write(true);
    sc_start(20, SC_NS);
    
    // ب) غیرفعال کردن ریست (شروع کار واقعی مدار)
    rst.write(false);
    
    // ج) ادامه شبیه‌سازی تا زمانی که sc_stop() در Testbench صدا زده شود
    sc_start();

    // 6. پایان و تمیزکاری
    sc_close_vcd_trace_file(tf);
    delete top_module;
    
    return 0;
}