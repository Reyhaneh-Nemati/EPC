#include "Distance_Unit.h"
#include <cmath>

void Distance_Unit::process() {
    out_ready.write(true);
    out_valid.write(false);
    wait();

    while(true) {
        if (in_valid.read()) {
            out_ready.write(false); 
            double sum = 0;
            int d = dims.read();
            
            for(int i=0; i<d; i++) {
                double diff = bst_pos[i].read() - cur_pos[i].read();
                sum += diff * diff;
                pass_cur[i].write(cur_pos[i].read()); 
                pass_bst[i].write(bst_pos[i].read());
            }
            out_dist.write(std::sqrt(sum));
            
            out_valid.write(true);
            do { wait(); } while(!in_ready.read());
            out_valid.write(false);
            out_ready.write(true);
        }
        wait();
    }
}