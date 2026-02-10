# ==========================================
# Makefile for Pipelined SystemC Project
# ==========================================

SYSTEMC_HOME ?= /usr/local/systemc

CXX = g++
CXXFLAGS = -I. -I$(SYSTEMC_HOME)/include -O2 -Wall -g -std=c++17

LDFLAGS = -L$(SYSTEMC_HOME)/lib-linux64 -lsystemc -lm -Wl,-rpath,$(SYSTEMC_HOME)/lib-linux64

TARGET = sim

SRCS = main.cpp \
       CPU.cpp \
       Penguin.cpp \
       Distance_Unit.cpp \
       Fitness_Unit.cpp \
       Heat_Unit.cpp \
       Update_Unit.cpp \
       Update_Wrapper.cpp

OBJS = $(SRCS:.cpp=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	@echo "Linking $(TARGET)..."
	$(CXX) -o $@ $(OBJS) $(LDFLAGS)
	@echo "Build successful! Run with: ./$(TARGET)"

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@


clean:
	rm -f $(OBJS) $(TARGET) *.vcd

.PHONY: all clean