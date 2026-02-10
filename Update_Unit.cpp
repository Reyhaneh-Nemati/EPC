#include "Update_Unit.h"
#include <cmath>
#include <algorithm>
#include "definitions.h"

void Update_Unit::process() {
    // Initial State
    out_ready.write(true);
    out_valid.write(false);
    for(int i=0; i<MAX_DIMENSIONS; i++) out_pos[i].write(0.0);
    wait();

    while(true) {
        if (in_valid.read()) {
            out_ready.write(false);
            
            float Q = in_Q.read();
            float scale = 0.1f + 0.9f * (1.0f - Q);
            float m_val = mutation_val.read();
            float rnd = rand_val.read();
            float range = high.read() - low.read(); 
            float mutation_term = m_val * ((rnd * 2.0f) - 1.0f) * range; 

            int start = start_dim.read();
            int end = end_dim.read();
            float l_bound = low.read();
            float h_bound = high.read();

            // Process within the assigned slice
            for(int i = start; i < end; ) {
                // If we have at least 2 dimensions left, do spiral pair
                if (i + 1 < end) {
                    float xc = in_cur[i].read();   float yc = in_cur[i+1].read();
                    float xb = in_bst[i].read();   float yb = in_bst[i+1].read();
                    
                    float dx = xb - xc; float dy = yb - yc;
                    float dist = std::sqrt(dx*dx + dy*dy);
                    float tc = std::atan2(yc, xc); float tb = std::atan2(yb, xb);
                    
                    float t_new = tc + Q * (tb - tc);
                    float r_k = (dist * scale); 
                    
                    float sx = r_k * std::cos(t_new + SPIRAL_PARAM_B);
                    float sy = r_k * std::sin(t_new + SPIRAL_PARAM_B);

                    float nx = xb - sx + mutation_term; 
                    float ny = yb - sy + mutation_term; 

                    out_pos[i].write(std::max(l_bound, std::min(h_bound, nx)));
                    out_pos[i+1].write(std::max(l_bound, std::min(h_bound, ny)));
                    i += 2;
                } 
                else {
                    // Handle Odd Dimension (Single index left in slice)
                    float xc = in_cur[i].read();
                    float xb = in_bst[i].read();
                    // Linear interpolation approach for single dimension
                    float nx = xc + Q * (xb - xc) + mutation_term;
                    out_pos[i].write(std::max(l_bound, std::min(h_bound, nx)));
                    i += 1;
                }
            }
            
            out_valid.write(true);
            // Wait for downstream to accept result
            while(!in_ready.read()) wait();
            out_valid.write(false);
            out_ready.write(true);
        }
        wait();
    }
}