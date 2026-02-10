#ifndef DEFINITIONS_H
#define DEFINITIONS_H

#include <systemc.h>

const int MAX_DIMENSIONS = 100;
const int MAX_POPULATION = 50;
const int NUM_UPDATE_UNITS = 4; 

const float SPIRAL_PARAM_A = 1.0f;
const float SPIRAL_PARAM_B = 0.5f;

const float PARAMS_START_MU = 0.05f; 
const float PARAMS_START_MUT = 0.5f; 

enum FunctionType {
FUNC_SPHERE = 0,
FUNC_ROSENBROCK = 1
};

#endif