#include "Penguin.h"
#include <cstdlib> 
#include <iostream>

Penguin::Penguin() {
    cost = 0.0;
    for (int i = 0; i < MAX_DIMENSIONS; i++) {
        position[i] = 0.0;
    }
}

void Penguin::initialize_random(int dims) {
    for (int i = 0; i < dims; i++) {
        float r = static_cast<float>(rand()) / static_cast<float>(RAND_MAX);
        
        position[i] = LOWER_BOUND + r * (UPPER_BOUND - LOWER_BOUND);
    }
    cost = 0.0; 
}