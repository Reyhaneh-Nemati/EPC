#ifndef UPDATE_UNIT_H
#define UPDATE_UNIT_H

#include "definitions.h"

SC_MODULE(Update_Unit) {
    sc_in<bool> clk;
    sc_in<bool> rst;

    // Handshakes
    sc_in<bool>  in_valid;
    sc_out<bool> out_ready;
    sc_out<bool> out_valid;
    sc_in<bool>  in_ready;

    // Data Inputs
    sc_in<float> in_Q;
    sc_in<float> in_cur[MAX_DIMENSIONS];
    sc_in<float> in_bst[MAX_DIMENSIONS];
    
    // Control/Params
    sc_in<float> mutation_val; 
    sc_in<float> rand_val;     
    sc_in<float> low, high;
    
    // Slice indices: tells this unit which part of the vector to update
    sc_in<int>   start_dim;
    sc_in<int>   end_dim;

    // Data Output
    sc_out<float> out_pos[MAX_DIMENSIONS];

    void process();

    SC_CTOR(Update_Unit) {
        SC_CTHREAD(process, clk.pos());
        reset_signal_is(rst, true);
    }
};
#endif