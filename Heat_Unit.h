#ifndef HEAT_UNIT_H
#define HEAT_UNIT_H
#include "definitions.h"

SC_MODULE(Heat_Unit) {
    sc_in<bool> clk, rst;
    sc_in<bool> in_valid;   sc_out<bool> out_ready;
    sc_out<bool> out_valid; sc_in<bool> in_ready;

    sc_in<double> in_dist;
    sc_in<double> mu;
    sc_out<double> out_Q;

    sc_in<double> in_cur[MAX_DIMENSIONS];  sc_out<double> pass_cur[MAX_DIMENSIONS];
    sc_in<double> in_bst[MAX_DIMENSIONS];  sc_out<double> pass_bst[MAX_DIMENSIONS];

    void process();
    SC_CTOR(Heat_Unit) { SC_CTHREAD(process, clk.pos()); reset_signal_is(rst, true); }
};
#endif