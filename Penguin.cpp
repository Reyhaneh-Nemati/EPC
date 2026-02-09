#include "Penguin.h"
#include <cstdlib> 
#include <iostream>

Penguin::Penguin() {
    cost = 0.0;
    for (int i = 0; i < MAX_DIMENSIONS; i++) {
        position[i] = 0.0;
    }
}

void Penguin::initialize_random(int dims, float low, float high) {
    for (int i = 0; i < dims; i++) {
        float r = static_cast<float>(rand()) / static_cast<float>(RAND_MAX);
        position[i] = low + r * (high - low);
    }
    cost = 0.0; 
}