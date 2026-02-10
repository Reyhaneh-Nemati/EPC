#ifndef DEFINITIONS_H
#define DEFINITIONS_H

#include <systemc.h>

const int MAX_DIMENSIONS = 100;
const int MAX_POPULATION = 50;

// مقادیر کد پایتون
const float SPIRAL_PARAM_A = 1.0f;
const float SPIRAL_PARAM_B = 0.5f;

// مقادیر اولیه برای کاهش هندسی (Geometric Decay)
const float PARAMS_START_MU = 0.05f;  // مثل پایتون کم شروع می‌کنیم
const float PARAMS_START_MUT = 0.5f;  // جهش اولیه

enum HW_Op_Mode {
    OP_CALC_COST = 0,
    OP_UPDATE_POS = 1
};

enum FunctionType { 
    FUNC_SPHERE = 0, 
    FUNC_ROSENBROCK = 1 
};

#endif