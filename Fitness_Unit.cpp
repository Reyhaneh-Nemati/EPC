#include "Fitness_Unit.h"

void Fitness_Unit::process() {
    out_ready.write(true);
    out_valid.write(false);
    wait();

    while(true) {
        if (in_valid.read()) {
            out_ready.write(false);
            float sum = 0;
            int d = dims.read();

            if (f_type.read() == FUNC_SPHERE) {
                for(int i=0; i<d; i++) {
                    float val = in_pos[i].read();
                    sum += val * val;
                }
            }
            // Add Rosenbrock or others here...

            out_cost.write(sum);
            for(int i=0; i<d; i++) pass_pos[i].write(in_pos[i].read());

            out_valid.write(true);
            do { wait(); } while(!in_ready.read());
            out_valid.write(false);
            out_ready.write(true);
        }
        wait();
    }
}