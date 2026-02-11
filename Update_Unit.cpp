#include "Update_Unit.h"
#include <cmath>
#include <algorithm>
#include "definitions.h"

void Update_Unit::process() {
    out_ready.write(true);
    out_valid.write(false);
    for(int i=0; i<MAX_DIMENSIONS; i++) out_pos[i].write(0.0);
    wait();

    while(true) {
        if (in_valid.read()) {
            out_ready.write(false);
            
            double Q = in_Q.read();
            double scale = 0.1 + 0.9 * (1.0 - Q);
            double m_val = mutation_val.read();
            double rnd = rand_val.read();
            double range = high.read() - low.read(); 
            double mutation_term = m_val * ((rnd * 2.0) - 1.0) * range; 

            int start = start_dim.read();
            int end = end_dim.read();
            double l_bound = low.read();
            double h_bound = high.read();

            for(int i = start; i < end; ) {
                if (i + 1 < end) {
                    double xc = in_cur[i].read();   double yc = in_cur[i+1].read();
                    double xb = in_bst[i].read();   double yb = in_bst[i+1].read();
                    
                    double dx = xb - xc; double dy = yb - yc;
                    double dist = std::sqrt(dx*dx + dy*dy);
                    double tc = std::atan2(yc, xc); double tb = std::atan2(yb, xb);
                    
                    double t_new = tc + Q * (tb - tc);
                    double r_k = (dist * scale); 
                    
                    double sx = r_k * std::cos(t_new + SPIRAL_PARAM_B);
                    double sy = r_k * std::sin(t_new + SPIRAL_PARAM_B);

                    double nx = xb - sx + mutation_term; 
                    double ny = yb - sy + mutation_term; 

                    out_pos[i].write(std::max(l_bound, std::min(h_bound, nx)));
                    out_pos[i+1].write(std::max(l_bound, std::min(h_bound, ny)));
                    i += 2;
                } 
                else {
                    double xc = in_cur[i].read();
                    double xb = in_bst[i].read();
                    double nx = xc + Q * (xb - xc) + mutation_term;
                    out_pos[i].write(std::max(l_bound, std::min(h_bound, nx)));
                    i += 1;
                }
            }
            
            out_valid.write(true);
            while(!in_ready.read()) wait();
            out_valid.write(false);
            out_ready.write(true);
        }
        wait();
    }
}