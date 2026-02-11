#include "Penguin.h"
#include <cstdlib> 
#include <iostream>

Penguin::Penguin() {
    cost = 0.0;
    for (int i = 0; i < MAX_DIMENSIONS; i++) {
        position[i] = 0.0;
    }
}

void Penguin::initialize_random(int dims, double low, double high) {
    for (int i = 0; i < dims; i++) {
        double r = static_cast<double>(rand()) / static_cast<double>(RAND_MAX);
        position[i] = low + r * (high - low);
    }
    cost = 0.0; 
}