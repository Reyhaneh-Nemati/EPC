// ==========================================
// File: EPC_Unit.cpp
// Description: Hardware Accelerator Implementation
// ==========================================

#include "EPC_Unit.h"

void EPC_Unit::compute_process() {
    // --- Reset Logic (رفتار در زمان ریست) ---
    // تمام خروجی‌ها صفر می‌شوند
    done.write(false);
    cost_out.write(0.0);
    
    wait(); // منتظر لبه کلاک بعدی می‌مانیم

    // --- Main Operational Loop (حلقه بی‌پایان سخت‌افزار) ---
    while (true) {
        
        // 1. حالت بیکار (Idle): منتظر سیگنال start می‌مانیم
        while (start.read() == false) {
            wait();
        }

        // 2. شروع پردازش (Processing)
        // طبق داکیومنت، تابع Sphere مجموع مربعات است 
        float sum = 0.0;
        float current_val = 0.0;

        // شبیه‌سازی تاخیر سخت‌افزاری: فرض می‌کنیم خواندن و محاسبه چند سیکل طول می‌کشد
        // (این حلقه در سخت‌افزار واقعی می‌تواند Unroll شود)
        for (int i = 0; i < DIMENSIONS; i++) {
            current_val = position_in[i].read(); // خواندن مقدار از پورت
            sum += (current_val * current_val);  // محاسبه x^2
            wait(); // شبیه‌سازی تاخیر محاسبه برای هر بعد
        }

        // 3. نوشتن خروجی (Output)
        cost_out.write(sum); // قرار دادن نتیجه روی پورت خروجی
        
        // 4. اعلام پایان کار (Handshake)
        done.write(true);    // بالا بردن پرچم پایان
        
        // منتظر می‌مانیم تا نرم‌افزار سیگنال start را پایین بیاورد (Handshake کامل شود)
        while (start.read() == true) {
            wait();
        }
        
        // آماده شدن برای دور بعدی
        done.write(false);
        wait();
    }
}