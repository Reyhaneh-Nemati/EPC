#ifndef PENGUIN_H
#define PENGUIN_H

#include "definitions.h"

class Penguin {
public:
    double position[MAX_DIMENSIONS];
    double cost;

    Penguin();

    void initialize_random(int dims, double low, double high);
};

#endif 