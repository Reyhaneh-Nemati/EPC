#include "Heat_Unit.h"
#include <cmath>

void Heat_Unit::process() {
    out_ready.write(true);
    out_valid.write(false);
    wait();

    while(true) {
        if (in_valid.read()) {
            out_ready.write(false);
            double Q = std::exp(-mu.read() * in_dist.read());
            out_Q.write(Q);

            for(int i=0; i<MAX_DIMENSIONS; i++) {
                pass_cur[i].write(in_cur[i].read());
                pass_bst[i].write(in_bst[i].read());
            }

            out_valid.write(true);
            do { wait(); } while(!in_ready.read());
            out_valid.write(false);
            out_ready.write(true);
        }
        wait();
    }
}