#include <systemc.h>
#include "Top.h"
#include <ctime>    
#include <cstdlib>  

int sc_main(int argc, char* argv[]) {
    std::srand(std::time(0)); 

    sc_clock clk("SystemClock", 10, SC_NS);
    sc_signal<bool> rst;

    Top *top = new Top("Top_Level");
    top->clk(clk);
    top->rst(rst);

    sc_trace_file *tf = sc_create_vcd_trace_file("Waveform");
    sc_trace(tf, clk, "Clock");
    sc_trace(tf, top->sig_mon_cost, "Best_Cost");
    
    rst.write(true);
    sc_start(20, SC_NS);
    rst.write(false);

    sc_start();

    sc_close_vcd_trace_file(tf);
    delete top;
    return 0;
} 