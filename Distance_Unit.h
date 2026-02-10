#ifndef DISTANCE_UNIT_H
#define DISTANCE_UNIT_H
#include "definitions.h"

SC_MODULE(Distance_Unit) {
    sc_in<bool> clk, rst;
    sc_in<bool> in_valid;    // From CPU
    sc_out<bool> out_ready;  // To CPU
    
    sc_out<bool> out_valid;  // To Stage 2
    sc_in<bool> in_ready;    // From Stage 2

    sc_in<float> cur_pos[MAX_DIMENSIONS];
    sc_in<float> bst_pos[MAX_DIMENSIONS];
    sc_in<int> dims;

    sc_out<float> out_dist;
    // We pass the positions through the pipeline because S3 needs them later
    sc_out<float> pass_cur[MAX_DIMENSIONS];
    sc_out<float> pass_bst[MAX_DIMENSIONS];

    void process();

    SC_CTOR(Distance_Unit) { SC_CTHREAD(process, clk.pos()); reset_signal_is(rst, true); }
};
#endif