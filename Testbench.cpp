// ==========================================
// File: Testbench.cpp
// Description: Implementation of Software/Control Logic
// ==========================================

#include "Testbench.h"
#include <iomanip> // برای چاپ تمیز اعداد

void Testbench::software_process() {
    // --- 1. Initialization Phase ---
    // مقداردهی اولیه سیگنال‌های کنترلی
    start.write(false);
    for(int d=0; d<DIMENSIONS; d++) position_out[d].write(0.0);
    
    wait(); // صبر برای پایدار شدن سیستم

    std::cout << "--- [SW] Initializing Population ---" << std::endl;
    // تولید جمعیت اولیه (رندوم)
    for (int i = 0; i < POPULATION_SIZE; i++) {
        population[i].initialize_random();
    }

    // --- 2. Main Algorithm Loop ---
    for (int iter = 0; iter < MAX_ITERATIONS; iter++) {
        std::cout << "\n=== Iteration " << iter + 1 << " ===" << std::endl;

        // --- Step A: Calculate Fitness (ارسال به سخت‌افزار) ---
        for (int i = 0; i < POPULATION_SIZE; i++) {
            
            // الف) قرار دادن داده‌های پنگوئن روی سیم‌ها (Data unpacking)
            for (int d = 0; d < DIMENSIONS; d++) {
                position_out[d].write(population[i].position[d]);
            }

            // ب) صدور فرمان شروع (Handshake Start)
            start.write(true);
            
            // ج) منتظر شدن برای پاسخ سخت‌افزار
            do {
                wait();
            } while (done.read() == false);

            // د) خواندن نتیجه از روی سیم
            population[i].cost = cost_in.read();
            
            // ه) پایین آوردن سیگنال شروع (Handshake End)
            start.write(false);
            wait(); // یک سیکل صبر برای اطمینان
            
            // چاپ وضعیت (اختیاری)
            // population[i].print_status(i);
        }

        // --- Step B: Find Global Best (نرم‌افزاری انجام می‌شود) ---
        // اولین بار، اولین پنگوئن را بهترین فرض می‌کنیم
        if (iter == 0) {
            global_best_penguin = population[0];
        }

        for (int i = 0; i < POPULATION_SIZE; i++) {
            if (population[i].cost < global_best_penguin.cost) {
                global_best_penguin = population[i]; // کپی کردن آبجکت
            }
        }
        
        std::cout << "-> Best Cost so far: " << global_best_penguin.cost << std::endl;

        // --- Step C: Update Positions (فعلاً نرم‌افزاری) ---
        // طبق داکیومنت، اینجا باید حرکت مارپیچی انجام شود.
        // برای فاز اول پروژه، می‌توانیم فقط بخش محاسبه Cost را سخت‌افزاری داشته باشیم.
        // (این بخش در فازهای بعدی می‌تواند به سخت‌افزار منتقل شود)
        
        // نکته: کد آپدیت موقعیت (مارپیچ) کمی طولانی است. 
        // فعلاً جای آن را خالی می‌گذاریم تا ساختار اصلی اجرا شود.
    }

    // --- End of Simulation ---
    std::cout << "\n*** Simulation Finished ***" << std::endl;
    std::cout << "Global Best Fitness: " << global_best_penguin.cost << std::endl;
    
    sc_stop(); // توقف شبیه‌سازی SystemC
}