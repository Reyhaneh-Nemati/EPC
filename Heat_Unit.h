#ifndef HEAT_UNIT_H
#define HEAT_UNIT_H
#include "definitions.h"

SC_MODULE(Heat_Unit) {
    sc_in<bool> clk, rst;
    sc_in<bool> in_valid;   sc_out<bool> out_ready;
    sc_out<bool> out_valid; sc_in<bool> in_ready;

    sc_in<float> in_dist;
    sc_in<float> mu;
    sc_out<float> out_Q;

    // Forwarding positions from S1 to S3
    sc_in<float> in_cur[MAX_DIMENSIONS];  sc_out<float> pass_cur[MAX_DIMENSIONS];
    sc_in<float> in_bst[MAX_DIMENSIONS];  sc_out<float> pass_bst[MAX_DIMENSIONS];

    void process();
    SC_CTOR(Heat_Unit) { SC_CTHREAD(process, clk.pos()); reset_signal_is(rst, true); }
};
#endif