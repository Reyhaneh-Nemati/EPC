# ==========================================
# Makefile for Pipelined SystemC Project
# ==========================================

SYSTEMC_HOME ?= /usr/local/systemc

CXX = g++
CXXFLAGS = -I. -I$(SYSTEMC_HOME)/include -O2 -Wall -g -std=c++17

LDFLAGS = -L$(SYSTEMC_HOME)/lib-linux64 -lsystemc -lm -Wl,-rpath,$(SYSTEMC_HOME)/lib-linux64

TARGET = sim

# --- لیست فایل‌های منبع جدید (بر اساس تصویر شما) ---
SRCS = main.cpp \
       CPU.cpp \
       Penguin.cpp \
       Distance_Unit.cpp \
       Fitness_Unit.cpp \
       Heat_Unit.cpp \
       Update_Unit.cpp

# تبدیل خودکار لیست cpp به .o
OBJS = $(SRCS:.cpp=.o)

all: $(TARGET)

# قانون لینک کردن
$(TARGET): $(OBJS)
	@echo "Linking $(TARGET)..."
	$(CXX) -o $@ $(OBJS) $(LDFLAGS)
	@echo "Build successful! Run with: ./$(TARGET)"

# قانون کامپایل هر فایل
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# تمیزکاری
clean:
	rm -f $(OBJS) $(TARGET) *.vcd

.PHONY: all clean