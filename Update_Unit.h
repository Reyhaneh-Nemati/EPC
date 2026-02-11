#ifndef UPDATE_UNIT_H
#define UPDATE_UNIT_H

#include "definitions.h"
#include <cmath>

SC_MODULE(Update_Unit) {
    sc_in<bool> clk;
    sc_in<bool> rst;

    sc_in<bool>  in_valid;
    sc_out<bool> out_ready;
    sc_out<bool> out_valid;
    sc_in<bool>  in_ready;

    sc_in<double> in_Q;
    sc_in<double> in_cur[MAX_DIMENSIONS];
    sc_in<double> in_bst[MAX_DIMENSIONS];
    
    sc_in<double> mutation_val; 
    sc_in<double> rand_val;     
    sc_in<double> low, high;
    sc_in<int> func_type;
    
    sc_in<int>   start_dim;
    sc_in<int>   end_dim;

    sc_out<double> out_pos[MAX_DIMENSIONS];

    // Helper to map any angle (radians) to a LUT index [0, TRIG_LUT_SIZE-1]
    inline int get_trig_index(double angle) {
        // Normalize angle to [0, 2*PI]
        double wrapped = fmod(angle, 2.0 * M_PI);
        if (wrapped < 0) wrapped += 2.0 * M_PI;
        
        // Scale to LUT size
        return (int)((wrapped / (2.0 * M_PI)) * (TRIG_LUT_SIZE - 1));
    }

    void process();

    SC_CTOR(Update_Unit) {
        SC_CTHREAD(process, clk.pos());
        reset_signal_is(rst, true);
    }
};
#endif