#ifndef TOP_H
#define TOP_H

#include <systemc.h>
#include "Driver.h"
#include "Monitor.h"
#include "CPU.h"
#include "EPC_Unit.h"

SC_MODULE(Top) {
    sc_in<bool> clk;
    sc_in<bool> rst;

    sc_signal<bool> sig_sys_start;
    
    sc_signal<bool> sig_cfg_min_mode;
    sc_signal<float> sig_cfg_lb;
    sc_signal<float> sig_cfg_ub;

    sc_signal<int> sig_cfg_dims;
    sc_signal<int> sig_cfg_func;
    sc_signal<int> sig_cfg_pop;
    sc_signal<int> sig_cfg_max_iter;
    sc_signal<float> sig_cfg_target;

    sc_signal<bool> sig_hw_start;
    sc_signal<bool> sig_hw_done;
    sc_signal<int> sig_hw_dims;
    sc_signal<int> sig_hw_mode;      
    sc_signal<int> sig_hw_func_type; 
    sc_signal<float> sig_hw_rand;

    sc_signal<float> sig_param_mu;
    sc_signal<float> sig_param_mut;
    
    sc_signal<float> sig_hw_bound_low;
    sc_signal<float> sig_hw_bound_high;

    sc_signal<float> sig_hw_cur[MAX_DIMENSIONS];
    sc_signal<float> sig_hw_bst[MAX_DIMENSIONS];
    sc_signal<float> sig_hw_res_val; 
    sc_signal<float> sig_hw_res_pos[MAX_DIMENSIONS]; 

    sc_signal<float> sig_mon_cost;
    sc_signal<bool> sig_mon_done;

    Driver *driver; Monitor *monitor; CPU *cpu; EPC_Unit *hw;

    SC_CTOR(Top) {
        driver = new Driver("Driver");
        monitor = new Monitor("Monitor");
        cpu = new CPU("CPU");
        hw = new EPC_Unit("Hardware");

        driver->clk(clk);
        driver->sys_start(sig_sys_start);
        
        driver->cfg_minimize_mode(sig_cfg_min_mode); 
        driver->cfg_bound_low(sig_cfg_lb);           
        driver->cfg_bound_high(sig_cfg_ub);          

        driver->cfg_dims(sig_cfg_dims);
        driver->cfg_func(sig_cfg_func);
        driver->cfg_pop_size(sig_cfg_pop);
        driver->cfg_max_iter(sig_cfg_max_iter);
        driver->cfg_target(sig_cfg_target);

        cpu->clk(clk); cpu->rst(rst);
        cpu->sys_start(sig_sys_start);
        
        cpu->cfg_minimize_mode(sig_cfg_min_mode); 
        cpu->cfg_bound_low(sig_cfg_lb);          
        cpu->cfg_bound_high(sig_cfg_ub);          

        cpu->cfg_dims(sig_cfg_dims);
        cpu->cfg_func(sig_cfg_func);
        cpu->cfg_pop_size(sig_cfg_pop);
        cpu->cfg_max_iter(sig_cfg_max_iter);
        cpu->cfg_target_err(sig_cfg_target);

        cpu->hw_start(sig_hw_start);
        cpu->hw_done(sig_hw_done);
        cpu->hw_dims(sig_hw_dims);
        cpu->hw_mode(sig_hw_mode);
        cpu->hw_func_type(sig_hw_func_type);
        cpu->hw_rand(sig_hw_rand);
        
        cpu->hw_param_mu(sig_param_mu);
        cpu->hw_param_mut(sig_param_mut);
        
        cpu->hw_bound_low(sig_hw_bound_low);  
        cpu->hw_bound_high(sig_hw_bound_high); 

        cpu->hw_res_val(sig_hw_res_val);
        cpu->monitor_best_cost(sig_mon_cost);
        cpu->monitor_iter_done(sig_mon_done);

        hw->clk(clk); hw->rst(rst);
        hw->start(sig_hw_start);
        hw->done(sig_hw_done);
        hw->active_dims(sig_hw_dims);
        hw->operation_mode(sig_hw_mode);
        hw->func_type(sig_hw_func_type);
        hw->rand_val(sig_hw_rand);
        
        hw->param_mu(sig_param_mu);
        hw->param_mutation(sig_param_mut);
        
        hw->bound_low(sig_hw_bound_low);   
        hw->bound_high(sig_hw_bound_high); 
        
        hw->result_val(sig_hw_res_val);

        for(int i=0; i<MAX_DIMENSIONS; i++) {
            cpu->hw_current_pos[i](sig_hw_cur[i]);
            cpu->hw_best_pos[i](sig_hw_bst[i]);
            cpu->hw_res_pos[i](sig_hw_res_pos[i]);
            hw->current_pos[i](sig_hw_cur[i]);
            hw->best_pos[i](sig_hw_bst[i]);
            hw->result_pos[i](sig_hw_res_pos[i]);
        }

        monitor->clk(clk);
        monitor->sys_start(sig_sys_start);
        monitor->best_cost(sig_mon_cost);
        monitor->iter_done(sig_mon_done);
        monitor->current_mu(sig_param_mu);
        monitor->current_mut(sig_param_mut);
    }

    ~Top() { delete driver; delete monitor; delete cpu; delete hw; }
};
#endif