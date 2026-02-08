#include <systemc.h>

// A simple module to test SystemC
SC_MODULE(Hello) {
    SC_CTOR(Hello) {
        SC_THREAD(main_thread);
    }
    void main_thread() {
        std::cout << "SystemC " << sc_version() << " initialized successfully!" << std::endl;
        std::cout << "Time is: " << sc_time_stamp() << std::endl;
    }
};

int sc_main(int argc, char* argv[]) {
    Hello h("hello_instance");
    sc_start();
    return 0;
}