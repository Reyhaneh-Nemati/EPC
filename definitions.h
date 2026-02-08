// ==========================================
// File: definitions.h
// Description: Global constants and parameters for EPC Project
// ==========================================

#ifndef DEFINITIONS_H
#define DEFINITIONS_H

#include <systemc.h>

// پارامترهای کلی مسئله
// طبق صفحه 9 داکیومنت، ابعاد و تعداد پنگوئن‌ها برای تست 4 در نظر گرفته شده است [cite: 143]
const int DIMENSIONS = 4;        // تعداد متغیرهای تصمیم (D)
const int POPULATION_SIZE = 4;   // تعداد پنگوئن‌ها (N)
const int MAX_ITERATIONS = 100;  // شرط توقف (T_max) [cite: 92]

// محدودیت‌های فضای جستجو [cite: 73]
const float LOWER_BOUND = -10.0;
const float UPPER_BOUND = 10.0;

// پارامترهای الگوریتم EPC
const float M_INITIAL = 0.5;     // پارامتر M اولیه [cite: 134]
const float MU_INITIAL = 0.05;   // پارامتر MU اولیه [cite: 113]
const float A_PARAM = 1.0;       // پارامتر مارپیچ a [cite: 118]
const float B_PARAM = 0.5;       // پارامتر مارپیچ b [cite: 118]

#endif // DEFINITIONS_H