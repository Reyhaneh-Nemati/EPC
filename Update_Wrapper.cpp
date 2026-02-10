#include "Update_Wrapper.h"

void Update_Wrapper::monitor_logic() {
    // Initialization
    u_in_valid.write(false);
    u_in_ready.write(false);
    out_ready.write(true);
    out_valid.write(false);
    wait();

    while (true) {
        if (in_valid.read()) {
            out_ready.write(false);
            
            // 1. Calculate Slices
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
            wait(); // Allow signals to settle

            // 2. Trigger all Units
            u_in_valid.write(true);
            
            // Wait until all units have accepted the start signal
            bool all_ready;
            do {
                wait();
                all_ready = true;
                for(int i=0; i<NUM_UPDATE_UNITS; i++) {
                    if (u_out_ready[i].read()) all_ready = false; 
                }
            } while (!all_ready);
            u_in_valid.write(false);

            // 3. Wait for all Units to finish
            bool all_valid;
            do {
                wait();
                all_valid = true;
                for(int i=0; i<NUM_UPDATE_UNITS; i++) {
                    if (!u_out_valid[i].read()) all_valid = false;
                }
            } while (!all_valid);

            // 4. Merge Results into main out_pos
            for (int i = 0; i < NUM_UPDATE_UNITS; i++) {
                int start = u_start[i].read();
                int end = u_end[i].read();
                for (int d = start; d < end; d++) {
                    out_pos[d].write(u_out_pos[i][d].read());
                }
            }

            // 5. Signal Downstream
            out_valid.write(true);
            u_in_ready.write(true); // Tell sub-units we consumed their data

            while (!in_ready.read()) wait();

            out_valid.write(false);
            u_in_ready.write(false);
            out_ready.write(true);
        }
        wait();
    }
}