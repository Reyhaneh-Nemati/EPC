#include <systemc.h>
#include "Top.h"
#include <ctime>    
#include <cstdlib>  

int sc_main(int argc, char* argv[]) {
    std::srand(std::time(0)); 

    sc_clock clk("SystemClock", 10, SC_NS);

    Top *top = new Top("Top_Level");
    top->clk(clk);
    
    sc_trace_file *tf = sc_create_vcd_trace_file("Waveform");
    sc_trace(tf, clk, "Clock");
    sc_trace(tf, top->sig_mon_cost, "Best_Cost");
    
    sc_trace(tf, top->sig_master_rst, "Global_Reset"); 
    
    std::cout << "\nStarting Pipelined Simulation..." << std::endl;
    
    sc_start(); 

    sc_close_vcd_trace_file(tf);
    std::cout << "Simulation Finished." << std::endl;
    delete top;
    return 0;
}