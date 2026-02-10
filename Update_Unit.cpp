#include "Update_Unit.h"
#include <cmath>
#include <algorithm>

void Update_Unit::process() {
    out_ready.write(true);
    out_valid.write(false);
    wait();

    while(true) {
        if (in_valid.read()) {
            out_ready.write(false);
            float Q = in_Q.read();
            float scale = 0.2f + 0.8f * (1.0f - Q);
            int d = dims.read();

            for(int i=0; i < d; i+=2) {
                float xc = in_cur[i].read();   float yc = in_cur[i+1].read();
                float xb = in_bst[i].read();   float yb = in_bst[i+1].read();
                
                float dx = xb - xc; float dy = yb - yc;
                float dist = std::sqrt(dx*dx + dy*dy);
                float tc = std::atan2(yc, xc); float tb = std::atan2(yb, xb);
                
                float t_new = tc + Q * (tb - tc);
                float sx = (dist * scale) * std::cos(t_new + SPIRAL_PARAM_B);
                float sy = (dist * scale) * std::sin(t_new + SPIRAL_PARAM_B);

                float nx = xb - sx + mutation_val.read();
                float ny = yb - sy + mutation_val.read();

                out_pos[i].write(std::max(low.read(), std::min(high.read(), nx)));
                out_pos[i+1].write(std::max(low.read(), std::min(high.read(), ny)));
            }
            
            out_valid.write(true);
            do { wait(); } while(!in_ready.read());
            out_valid.write(false);
            out_ready.write(true);
        }
        wait();
    }
}