#ifndef DEFINITIONS_H
#define DEFINITIONS_H

#include <systemc.h>

const int MAX_DIMENSIONS = 100;
const int MAX_POPULATION = 200;
const int NUM_UPDATE_UNITS = 4; 

const double SPIRAL_PARAM_A = 1.0;
const double SPIRAL_PARAM_B = 0.5;

const double PARAMS_START_MU = 0.05; 
const double PARAMS_START_MUT = 0.5; 

enum FunctionType {
FUNC_SPHERE = 0,
FUNC_ROSENBROCK = 1
};

#endif