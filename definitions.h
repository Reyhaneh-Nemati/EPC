#ifndef DEFINITIONS_H
#define DEFINITIONS_H

#include <systemc.h>

const int MAX_DIMENSIONS = 100;
const int MAX_POPULATION = 50;
const int NUM_UPDATE_UNITS = 4; // Parallelization factor for Stage 3

const float SPIRAL_PARAM_A = 1.0f;
const float SPIRAL_PARAM_B = 0.5f;

// Parameter schedule constants for CPU
const float PARAMS_START = 0.5f;
const float PARAMS_END   = 0.05f;

enum FunctionType {
FUNC_SPHERE = 0,
FUNC_ROSENBROCK = 1
};

#endif