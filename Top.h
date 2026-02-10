#ifndef TOP_H
#define TOP_H

#include <systemc.h>
#include "CPU.h"
#include "Distance_Unit.h"
#include "Heat_Unit.h"
#include "Update_Wrapper.h" 
#include "Fitness_Unit.h"
#include "Monitor.h"
#include "Driver.h"

SC_MODULE(Top) {
    sc_in<bool> clk;

    // Signals
    sc_signal<bool> sig_master_rst;
    sc_signal<bool> sig_sys_start;
    sc_signal<bool> sig_sim_done;
    sc_signal<float> sig_mon_cost;
    sc_signal<bool> sig_mon_done;

    sc_signal<bool>  sig_cfg_min_mode;
    sc_signal<float> sig_cfg_low, sig_cfg_high, sig_cfg_target;
    sc_signal<int>   sig_cfg_dims, sig_cfg_func, sig_cfg_pop, sig_cfg_iter;

    sc_signal<int>   sig_hw_dims, sig_hw_func;
    sc_signal<float> sig_hw_mu, sig_hw_mut, sig_hw_low, sig_hw_high, sig_hw_rand;

    // Pipeline Handshakes
    sc_signal<bool> v01, r01;
    sc_signal<bool> v12, r12; 
    sc_signal<bool> v23, r23; 
    sc_signal<bool> v34, r34; 
    sc_signal<bool> v40, r40; 

    // Data Signals
    sc_signal<float> sig_dist_12; 
    sc_signal<float> sig_q_23;    
    sc_signal<float> sig_cost_40; 
    
    sc_signal<float> sig_pos_01[MAX_DIMENSIONS], sig_bst_01[MAX_DIMENSIONS];
    sc_signal<float> sig_pos_12[MAX_DIMENSIONS], sig_bst_12[MAX_DIMENSIONS];
    sc_signal<float> sig_pos_23[MAX_DIMENSIONS], sig_bst_23[MAX_DIMENSIONS];
    sc_signal<float> sig_pos_34[MAX_DIMENSIONS];
    sc_signal<float> sig_pos_40[MAX_DIMENSIONS];

    // Modules
    CPU               *cpu;
    Distance_Unit     *s1_dist;
    Heat_Unit         *s2_heat;
    Update_Wrapper    *s3_update; 
    Fitness_Unit      *s4_fitness;
    Monitor           *monitor;
    Driver            *driver;

    SC_CTOR(Top) {
        cpu        = new CPU("CPU_Manager");
        monitor    = new Monitor("Monitor_Module");
        driver     = new Driver("Driver_Module");
        s1_dist    = new Distance_Unit("S1_Distance");
        s2_heat    = new Heat_Unit("S2_Heat");
        s3_update  = new Update_Wrapper("S3_Update_Wrapper"); 
        s4_fitness = new Fitness_Unit("S4_Fitness");

        // --- DRIVER ---
        driver->clk(clk);
        driver->rst_out(sig_master_rst); 
        driver->sys_start(sig_sys_start);
        driver->done(sig_sim_done);
        driver->cfg_minimize_mode(sig_cfg_min_mode);
        driver->cfg_bound_low(sig_cfg_low);
        driver->cfg_bound_high(sig_cfg_high);
        driver->cfg_dims(sig_cfg_dims);
        driver->cfg_func(sig_cfg_func);
        driver->cfg_pop_size(sig_cfg_pop);
        driver->cfg_max_iter(sig_cfg_iter);
        driver->cfg_target(sig_cfg_target);

        // --- MONITOR Wiring (UPDATED) ---
        monitor->clk(clk);
        monitor->sys_start(sig_sys_start);
        monitor->best_cost(sig_mon_cost);
        monitor->iter_done(sig_mon_done);
        monitor->current_mu(sig_hw_mu);    
        monitor->current_mut(sig_hw_mut);
        // اتصالات جدید برای نمایش اطلاعات در هدر
        monitor->cfg_pop(sig_cfg_pop);
        monitor->cfg_dims(sig_cfg_dims);
        monitor->cfg_iter(sig_cfg_iter);
        monitor->cfg_func(sig_cfg_func);
        monitor->cfg_min_mode(sig_cfg_min_mode);

        // --- RESET Connections ---
        cpu->rst(sig_master_rst); 
        s1_dist->rst(sig_master_rst);
        s2_heat->rst(sig_master_rst);
        s3_update->rst(sig_master_rst);
        s4_fitness->rst(sig_master_rst);

        // --- CPU ---
        cpu->clk(clk); 
        cpu->sys_start(sig_sys_start);
        cpu->sim_done(sig_sim_done);
        
        cpu->cfg_minimize_mode(sig_cfg_min_mode);
        cpu->cfg_bound_low(sig_cfg_low); cpu->cfg_bound_high(sig_cfg_high);
        cpu->cfg_dims(sig_cfg_dims); cpu->cfg_func(sig_cfg_func);
        cpu->cfg_pop_size(sig_cfg_pop); cpu->cfg_max_iter(sig_cfg_iter);
        cpu->cfg_target_err(sig_cfg_target);

        cpu->hw_dims(sig_hw_dims);
        cpu->hw_func_type(sig_hw_func);
        cpu->hw_param_mu(sig_hw_mu); 
        cpu->hw_param_mut(sig_hw_mut);
        cpu->hw_bound_low(sig_hw_low); 
        cpu->hw_bound_high(sig_hw_high);
        cpu->hw_rand(sig_hw_rand); 

        cpu->hw_out_valid(v01);  cpu->hw_in_ready(r01);
        cpu->hw_in_valid(v40);   cpu->hw_out_ready(r40);
        for(int i=0; i<MAX_DIMENSIONS; i++) {
            cpu->hw_current_pos[i](sig_pos_01[i]);
            cpu->hw_best_pos[i](sig_bst_01[i]);
            cpu->hw_res_pos[i](sig_pos_40[i]);
        }
        cpu->hw_res_val(sig_cost_40);
        
        cpu->monitor_best_cost(sig_mon_cost); 
        cpu->monitor_iter_done(sig_mon_done);

        // --- STAGE 1 ---
        s1_dist->clk(clk); 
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

        // --- STAGE 2 ---
        s2_heat->clk(clk); 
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

        // --- STAGE 3 (Wrapper) ---
        s3_update->clk(clk); 
        s3_update->in_valid(v23);  s3_update->out_ready(r23);
        s3_update->out_valid(v34); s3_update->in_ready(r34);
        s3_update->in_Q(sig_q_23);
        s3_update->mutation_val(sig_hw_mut);
        s3_update->rand_val(sig_hw_rand); 
        s3_update->low(sig_hw_low);   
        s3_update->high(sig_hw_high);
        s3_update->dims(sig_hw_dims); 
        
        for(int i=0; i<MAX_DIMENSIONS; i++) {
            s3_update->in_cur[i](sig_pos_23[i]);
            s3_update->in_bst[i](sig_bst_23[i]);
            s3_update->out_pos[i](sig_pos_34[i]);
        }

        // --- STAGE 4 ---
        s4_fitness->clk(clk); 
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