#ifndef EPC_UNIT_H
#define EPC_UNIT_H

#include "definitions.h"

SC_MODULE(EPC_Unit) {
    sc_in<bool> clk;
    sc_in<bool> rst;
    sc_in<bool> start;
    sc_out<bool> done;

    sc_in<int> active_dims;
    sc_in<int> operation_mode;
    sc_in<int> func_type;

    sc_in<float> param_mu;
    sc_in<float> param_mutation;

    sc_in<float> bound_low;
    sc_in<float> bound_high;

    sc_in<float> current_pos[MAX_DIMENSIONS];
    sc_in<float> best_pos[MAX_DIMENSIONS];
    sc_in<float> rand_val; 

    sc_out<float> result_val;
    sc_out<float> result_pos[MAX_DIMENSIONS];

    void process();

    SC_CTOR(EPC_Unit) {
        SC_CTHREAD(process, clk.pos());
        reset_signal_is(rst, true);
    }
};
#endif