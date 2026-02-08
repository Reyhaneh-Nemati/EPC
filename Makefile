# مسیر نصب SystemC (این خط را متناسب با سیستم خود تغییر دهید)
# مثال: /usr/local/systemc-2.3.3
SYSTEMC_HOME ?= /usr/local/systemc-2.3.3

# تنظیمات کامپایلر
CXX = g++
CXXFLAGS = -I. -I$(SYSTEMC_HOME)/include -O2 -Wall
LDFLAGS = -L$(SYSTEMC_HOME)/lib-linux64 -lsystemc -lm

# اسم فایل اجرایی نهایی
TARGET = epc_project

# لیست تمام فایل‌های سورس
SRCS = main.cpp \
       Penguin.cpp \
       Testbench.cpp \
       EPC_Unit.cpp

# تبدیل لیست سورس‌ها به آبجکت‌فایل‌ها
OBJS = $(SRCS:.cpp=.o)

# دستور اصلی (all)
all: $(TARGET)

# لینک کردن آبجکت‌ها و ساخت فایل اجرایی
$(TARGET): $(OBJS)
	$(CXX) -o $@ $(OBJS) $(LDFLAGS)

# کامپایل هر فایل cpp به o
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# دستور پاکسازی (clean)
clean:
	rm -f $(OBJS) $(TARGET) Waveform.vcd

.PHONY: all clean