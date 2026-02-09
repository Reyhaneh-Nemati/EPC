#ifndef PENGUIN_H
#define PENGUIN_H

#include "definitions.h"

class Penguin {
public:
    float position[MAX_DIMENSIONS];
    float cost;

    Penguin();

    void initialize_random(int dims, float low, float high);
};

#endif 