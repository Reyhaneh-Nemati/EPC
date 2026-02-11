#ifndef FITNESS_UNIT_H
#define FITNESS_UNIT_H
#include "definitions.h"

SC_MODULE(Fitness_Unit) {
    sc_in<bool> clk, rst;
    sc_in<bool> in_valid;   sc_out<bool> out_ready;
    sc_out<bool> out_valid; sc_in<bool> in_ready; 

    sc_in<double> in_pos[MAX_DIMENSIONS];
    sc_in<int> dims, f_type;
    sc_out<double> out_cost;
    sc_out<double> pass_pos[MAX_DIMENSIONS]; 
    void process(); 
    
    SC_CTOR(Fitness_Unit) { SC_CTHREAD(process, clk.pos()); reset_signal_is(rst, true); }
};
#endif