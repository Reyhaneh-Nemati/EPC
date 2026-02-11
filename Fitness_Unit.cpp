#include "Fitness_Unit.h"
#include "definitions.h" 
#include <cmath> 

void Fitness_Unit::process() {
    out_ready.write(true);
    out_valid.write(false);
    out_cost.write(0.0);
    wait();

    while(true) {
        if (rst.read()) {
            out_ready.write(true);
            out_valid.write(false);
            wait();
            continue;
        }

        if (in_valid.read()) {
            out_ready.write(false); 
            
            double sum = 0.0f;
            int d = dims.read();
            int type = f_type.read(); 

            //std::cout << "[HW_Fitness] Calculating Type: " << type << " for Dims: " << d << std::endl;

            if (type == FUNC_SPHERE) {
                for(int i=0; i<d; i++) {
                    double val = in_pos[i].read();
                    sum += val * val;
                    pass_pos[i].write(val);
                }
            } 
            else if (type == FUNC_ROSENBROCK) {
                for(int i=0; i < d-1; i++) {
                    double xi = in_pos[i].read();
                    double xi1 = in_pos[i+1].read();
                    
                    double term1 = 100.0f * std::pow(xi1 - xi*xi, 2);
                    double term2 = std::pow(xi - 1.0f, 2);
                    
                    sum += term1 + term2;
                    
                    pass_pos[i].write(xi);
                }
                pass_pos[d-1].write(in_pos[d-1].read());
            }
            //std::cout << "[HW_Fitness] Resulting Cost: " << sum << std::endl;

            out_cost.write(sum);
            
            out_valid.write(true);
            do { wait(); } while(!in_ready.read());
            out_valid.write(false);
            
            out_ready.write(true); 
        }
        wait();
    }
}