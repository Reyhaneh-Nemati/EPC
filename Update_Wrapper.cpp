#include "Update_Wrapper.h"

void Update_Wrapper::monitor_logic() {
    u_in_valid.write(false);
    u_in_ready.write(false);
    out_ready.write(true);
    out_valid.write(false);
    
    wait(10); 

    while (true) {
        if (in_valid.read()) {
            out_ready.write(false); 
            
            int total_dims = dims.read();
            int base_slice = total_dims / NUM_UPDATE_UNITS;
            int remainder = total_dims % NUM_UPDATE_UNITS;

            int current_start = 0;
            for (int i = 0; i < NUM_UPDATE_UNITS; i++) {
                int slice_size = base_slice + (i < remainder ? 1 : 0);
                u_start[i].write(current_start);
                u_end[i].write(current_start + slice_size);
                current_start += slice_size;
            }
            wait(); 

            while (true) {
                bool all_ready = true;
                for(int i=0; i<NUM_UPDATE_UNITS; i++) {
                    if (!u_out_ready[i].read()) all_ready = false;
                }
                if (all_ready) break;
                wait();
            }

            u_in_valid.write(true);
            
            while (true) {
                bool all_accepted = true;
                for(int i=0; i<NUM_UPDATE_UNITS; i++) {
                    if (u_out_ready[i].read()) all_accepted = false;
                }
                if (all_accepted) break;
                wait();
            }
            
            u_in_valid.write(false);

            while (true) {
                bool all_finished = true;
                for(int i=0; i<NUM_UPDATE_UNITS; i++) {
                    if (!u_out_valid[i].read()) all_finished = false;
                }
                if (all_finished) break;
                wait();
            }

            for (int i = 0; i < NUM_UPDATE_UNITS; i++) {
                int start = u_start[i].read();
                int end = u_end[i].read();
                for (int d = start; d < end; d++) {
                    out_pos[d].write(u_out_pos[i][d].read());
                }
            }

            out_valid.write(true); 
            
            u_in_ready.write(true); 

            while (!in_ready.read()) wait();

            while (true) {
                bool all_reset = true;
                for(int i=0; i<NUM_UPDATE_UNITS; i++) {
                    if (u_out_valid[i].read()) all_reset = false;
                }
                if (all_reset) break;
                wait();
            }

            out_valid.write(false);
            u_in_ready.write(false);
            out_ready.write(true); 
        }
        wait();
    }
}