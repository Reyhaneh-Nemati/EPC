// ==========================================
// File: Penguin.h
// Description: Data structure to represent a single Emperor Penguin
// This is a PURE C++ class (Software object), not a SystemC module.
// ==========================================

#ifndef PENGUIN_H
#define PENGUIN_H

#include "definitions.h"
#include <iostream>
#include <cstdlib> // برای تولید اعداد تصادفی
#include <cmath>

class Penguin {
public:
    // --- Data Members ---
    float position[DIMENSIONS]; 
    float cost;                 
    // --- Constructor ---
    Penguin();

    // --- Methods ---
    // تابع برای مقداردهی اولیه تصادفی (Initialization)
    void initialize_random();

    // تابع کمکی برای چاپ وضعیت پنگوئن (برای دیباگ کردن)
    void print_status(int id);
};

#endif // PENGUIN_H