// ==========================================
// File: Penguin.cpp
// Description: Implementation of Penguin class methods
// ==========================================

#include "Penguin.h"

// سازنده: مقادیر را صفر می‌کند
Penguin::Penguin() {
    cost = 0.0;
    for (int i = 0; i < DIMENSIONS; i++) {
        position[i] = 0.0;
    }
}

void Penguin::initialize_random() {
    for (int i = 0; i < DIMENSIONS; i++) {
        // تولید عدد تصادفی بین 0 و 1
        float r = static_cast<float>(rand()) / static_cast<float>(RAND_MAX);
        
        // فرمول: LB + r * (UB - LB)
        position[i] = LOWER_BOUND + r * (UPPER_BOUND - LOWER_BOUND);
    }
    // مقدار Cost هنوز نامشخص است (باید توسط سخت‌افزار محاسبه شود)
    cost = 0.0; 
}

// چاپ وضعیت پنگوئن در خروجی استاندارد
void Penguin::print_status(int id) {
    std::cout << "Penguin [" << id << "]: Cost = " << cost << " | Pos = [ ";
    for (int i = 0; i < DIMENSIONS; i++) {
        std::cout << position[i] << " ";
    }
    std::cout << "]" << std::endl;
}