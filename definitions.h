#ifndef DEFINITIONS_H
#define DEFINITIONS_H

#include <systemc.h>

const int MAX_DIMENSIONS = 20;
const int MAX_POPULATION = 50;
const int MAX_ITERATIONS = 50;

const float LOWER_BOUND = -10.0;
const float UPPER_BOUND = 10.0;

const float MU_INITIAL = 0.05; 
const float SPIRAL_PARAM_B = 0.5; 

enum HW_Op_Mode {
    OP_CALC_COST = 0,   
    OP_UPDATE_POS = 1   
};

enum FunctionType { 
    FUNC_SPHERE = 0, 
    FUNC_ROSENBROCK = 1 
};

#endif 