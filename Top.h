#ifndef TOP_H
#define TOP_H

#include <systemc.h>
#include "CPU.h"
#include "Distance_Unit.h"
#include "Heat_Unit.h"
#include "Update_Unit.h"
#include "Fitness_Unit.h"
#include "Monitor.h"
#include "Driver.h"

SC_MODULE(Top) {
    sc_in<bool> clk;
    sc_in<bool> rst;

    // --- 1. SYSTEM CONTROL SIGNALS ---
    sc_signal<bool> sig_sys_start;
    sc_signal<bool> sig_sim_done; // New Signal for Handshake
    sc_signal<float> sig_mon_cost;
    sc_signal<bool> sig_mon_done;

    // --- 2. CONFIGURATION SIGNALS (Driver -> CPU) ---
    sc_signal<bool>  sig_cfg_min_mode;
    sc_signal<float> sig_cfg_low, sig_cfg_high, sig_cfg_target;
    sc_signal<int>   sig_cfg_dims, sig_cfg_func, sig_cfg_pop, sig_cfg_iter;

    // --- 3. HARDWARE CONTROL SIGNALS (CPU -> Hardware) ---
    sc_signal<int>   sig_hw_dims, sig_hw_func;
    sc_signal<float> sig_hw_mu, sig_hw_mut, sig_hw_low, sig_hw_high, sig_hw_rand;

    // --- 4. PIPELINE HANDSHAKES (Valid/Ready) ---
    sc_signal<bool> v01, r01; // CPU -> S1
    sc_signal<bool> v12, r12; // S1 -> S2
    sc_signal<bool> v23, r23; // S2 -> S3
    sc_signal<bool> v34, r34; // S3 -> S4
    sc_signal<bool> v40, r40; // S4 -> CPU

    // --- 5. PIPELINE DATA WIRES ---
    sc_signal<float> sig_dist_12; 
    sc_signal<float> sig_q_23;    
    sc_signal<float> sig_cost_40; 
    
    // Position Forwarding Wires
    sc_signal<float> sig_pos_01[MAX_DIMENSIONS], sig_bst_01[MAX_DIMENSIONS];
    sc_signal<float> sig_pos_12[MAX_DIMENSIONS], sig_bst_12[MAX_DIMENSIONS];
    sc_signal<float> sig_pos_23[MAX_DIMENSIONS], sig_bst_23[MAX_DIMENSIONS];
    sc_signal<float> sig_pos_34[MAX_DIMENSIONS];
    sc_signal<float> sig_pos_40[MAX_DIMENSIONS];

    // Module Instances
    CPU           *cpu;
    Distance_Unit *s1_dist;
    Heat_Unit      *s2_heat;
    Update_Unit    *s3_update;
    Fitness_Unit   *s4_fitness;
    Monitor       *monitor;
    Driver        *driver;

    SC_CTOR(Top) {
        // --- INSTANTIATION ---
        cpu        = new CPU("CPU_Manager");
        monitor    = new Monitor("Monitor_Module");
        driver     = new Driver("Driver_Module");
        s1_dist    = new Distance_Unit("S1_Distance");
        s2_heat    = new Heat_Unit("S2_Heat");
        s3_update  = new Update_Unit("S3_Update");
        s4_fitness = new Fitness_Unit("S4_Fitness");

        // --- DRIVER WIRING ---
        driver->clk(clk);
        driver->sys_start(sig_sys_start);
        driver->done(sig_sim_done); // Connect new Handshake Input
        driver->cfg_minimize_mode(sig_cfg_min_mode);
        driver->cfg_bound_low(sig_cfg_low);
        driver->cfg_bound_high(sig_cfg_high);
        driver->cfg_dims(sig_cfg_dims);
        driver->cfg_func(sig_cfg_func);
        driver->cfg_pop_size(sig_cfg_pop);
        driver->cfg_max_iter(sig_cfg_iter);
        driver->cfg_target(sig_cfg_target);

        // --- MONITOR WIRING ---
        monitor->clk(clk);
        monitor->sys_start(sig_sys_start);
        monitor->best_cost(sig_mon_cost);
        monitor->iter_done(sig_mon_done);
        monitor->current_mu(sig_hw_mu);    
        monitor->current_mut(sig_hw_mut);

        // --- CPU WIRING ---
        cpu->clk(clk); cpu->rst(rst);
        
        // Input Config & Control
        cpu->sys_start(sig_sys_start);
        cpu->sim_done(sig_sim_done); // Connect new Handshake Output
        
        cpu->cfg_minimize_mode(sig_cfg_min_mode);
        cpu->cfg_bound_low(sig_cfg_low); 
        cpu->cfg_bound_high(sig_cfg_high);
        cpu->cfg_dims(sig_cfg_dims); 
        cpu->cfg_func(sig_cfg_func);
        cpu->cfg_pop_size(sig_cfg_pop); 
        cpu->cfg_max_iter(sig_cfg_iter);
        cpu->cfg_target_err(sig_cfg_target);

        // Output Control
        cpu->hw_dims(sig_hw_dims);
        cpu->hw_func_type(sig_hw_func);
        cpu->hw_param_mu(sig_hw_mu); 
        cpu->hw_param_mut(sig_hw_mut);
        cpu->hw_bound_low(sig_hw_low); 
        cpu->hw_bound_high(sig_hw_high);
        cpu->hw_rand(sig_hw_rand);

        // Handshake & Data
        cpu->hw_out_valid(v01);  cpu->hw_in_ready(r01);
        cpu->hw_in_valid(v40);   cpu->hw_out_ready(r40);
        for(int i=0; i<MAX_DIMENSIONS; i++) {
            cpu->hw_current_pos[i](sig_pos_01[i]);
            cpu->hw_best_pos[i](sig_bst_01[i]);
            cpu->hw_res_pos[i](sig_pos_40[i]);
        }
        cpu->hw_res_val(sig_cost_40);
        
        // Monitor Outputs from CPU
        cpu->monitor_best_cost(sig_mon_cost); 
        cpu->monitor_iter_done(sig_mon_done);

        // --- PIPELINE STAGE 1 (Distance) ---
        s1_dist->clk(clk); s1_dist->rst(rst);
        s1_dist->in_valid(v01);   s1_dist->out_ready(r01);
        s1_dist->out_valid(v12);  s1_dist->in_ready(r12);
        s1_dist->dims(sig_hw_dims);
        for(int i=0; i<MAX_DIMENSIONS; i++) {
            s1_dist->cur_pos[i](sig_pos_01[i]);
            s1_dist->bst_pos[i](sig_bst_01[i]);
            s1_dist->pass_cur[i](sig_pos_12[i]);
            s1_dist->pass_bst[i](sig_bst_12[i]);
        }
        s1_dist->out_dist(sig_dist_12);

        // --- PIPELINE STAGE 2 (Heat) ---
        s2_heat->clk(clk); s2_heat->rst(rst);
        s2_heat->in_valid(v12);   s2_heat->out_ready(r12);
        s2_heat->out_valid(v23);  s2_heat->in_ready(r23);
        s2_heat->mu(sig_hw_mu);   s2_heat->in_dist(sig_dist_12);
        s2_heat->out_Q(sig_q_23);
        for(int i=0; i<MAX_DIMENSIONS; i++) {
            s2_heat->in_cur[i](sig_pos_12[i]);
            s2_heat->in_bst[i](sig_bst_12[i]);
            s2_heat->pass_cur[i](sig_pos_23[i]);
            s2_heat->pass_bst[i](sig_bst_23[i]);
        }

        // --- PIPELINE STAGE 3 (Update) ---
        s3_update->clk(clk); s3_update->rst(rst);
        s3_update->in_valid(v23);  s3_update->out_ready(r23);
        s3_update->out_valid(v34); s3_update->in_ready(r34);
        s3_update->in_Q(sig_q_23);
        s3_update->mutation_val(sig_hw_mut);
        s3_update->low(sig_hw_low);   s3_update->high(sig_hw_high);
        s3_update->dims(sig_hw_dims);
        for(int i=0; i<MAX_DIMENSIONS; i++) {
            s3_update->in_cur[i](sig_pos_23[i]);
            s3_update->in_bst[i](sig_bst_23[i]);
            s3_update->out_pos[i](sig_pos_34[i]);
        }

        // --- PIPELINE STAGE 4 (Fitness) ---
        s4_fitness->clk(clk); s4_fitness->rst(rst);
        s4_fitness->in_valid(v34);  s4_fitness->out_ready(r34);
        s4_fitness->out_valid(v40); s4_fitness->in_ready(r40);
        s4_fitness->dims(sig_hw_dims); s4_fitness->f_type(sig_hw_func);
        for(int i=0; i<MAX_DIMENSIONS; i++) {
            s4_fitness->in_pos[i](sig_pos_34[i]);
            s4_fitness->pass_pos[i](sig_pos_40[i]);
        }
        s4_fitness->out_cost(sig_cost_40);
    }
};
#endif