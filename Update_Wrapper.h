#ifndef UPDATE_WRAPPER_H
#define UPDATE_WRAPPER_H

#include "Update_Unit.h"

SC_MODULE(Update_Wrapper) {
    sc_in<bool> clk;
    sc_in<bool> rst;

    // Outer Handshakes (Connected to Stage 2 and Stage 4)
    sc_in<bool>  in_valid;
    sc_out<bool> out_ready;
    sc_out<bool> out_valid;
    sc_in<bool>  in_ready;

    // Global Inputs
    sc_in<float> in_Q;
    sc_in<float> in_cur[MAX_DIMENSIONS];
    sc_in<float> in_bst[MAX_DIMENSIONS];
    sc_in<float> mutation_val; 
    sc_in<float> rand_val;     
    sc_in<float> low, high;
    sc_in<int>   dims;

    // Global Output
    sc_out<float> out_pos[MAX_DIMENSIONS];

    // Internal Units
    Update_Unit* units[NUM_UPDATE_UNITS];

    // Internal Signals for sub-units
    sc_signal<bool>  u_in_valid;
    sc_signal<bool>  u_out_ready[NUM_UPDATE_UNITS];
    sc_signal<bool>  u_out_valid[NUM_UPDATE_UNITS];
    sc_signal<bool>  u_in_ready;

    sc_signal<int>   u_start[NUM_UPDATE_UNITS];
    sc_signal<int>   u_end[NUM_UPDATE_UNITS];
    sc_signal<float> u_out_pos[NUM_UPDATE_UNITS][MAX_DIMENSIONS];

    void monitor_logic();

    SC_CTOR(Update_Wrapper) {
        for (int i = 0; i < NUM_UPDATE_UNITS; i++) {
            char name[20];
            sprintf(name, "Update_Unit_%d", i);
            units[i] = new Update_Unit(name);
            
            units[i]->clk(clk);
            units[i]->rst(rst);
            
            // Handshakes
            units[i]->in_valid(u_in_valid);
            units[i]->out_ready(u_out_ready[i]);
            units[i]->out_valid(u_out_valid[i]);
            units[i]->in_ready(u_in_ready);
            
            // Broadcast Data
            units[i]->in_Q(in_Q);
            units[i]->mutation_val(mutation_val);
            units[i]->rand_val(rand_val);
            units[i]->low(low);
            units[i]->high(high);
            
            for(int j=0; j<MAX_DIMENSIONS; j++) {
                units[i]->in_cur[j](in_cur[j]);
                units[i]->in_bst[j](in_bst[j]);
                units[i]->out_pos[j](u_out_pos[i][j]);
            }

            // Slice Indices
            units[i]->start_dim(u_start[i]);
            units[i]->end_dim(u_end[i]);
        }

        SC_CTHREAD(monitor_logic, clk.pos());
        reset_signal_is(rst, true);
    }
};

#endif