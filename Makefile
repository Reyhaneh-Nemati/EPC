# ==========================================
# Makefile for SystemC Project (Dev Container)
# ==========================================

# 1. تنظیم مسیر نصب SystemC
# نکته: اگر با خطا مواجه شدید، باید این مسیر را با مسیر واقعی در داکر عوض کنید.
# معمولاً در داکرها مسیر یکی از این دو است: /usr/local/systemc یا /opt/systemc
SYSTEMC_HOME ?= /usr/local/systemc

# 2. نام فایل اجرایی خروجی
TARGET = epc_project

# 3. تنظیمات کامپایلر
CXX = g++
# فلگ‌های کامپایل: شامل کردن هدرها و استاندارد C++14
CXXFLAGS = -I. -I$(SYSTEMC_HOME)/include -O2 -Wall -std=c++14

# 4. تنظیمات لینکر (اتصال کتابخانه‌ها)
# دستور -Wl,-rpath باعث می‌شود مسیر کتابخانه در خود فایل اجرایی ذخیره شود
LDFLAGS = -L$(SYSTEMC_HOME)/lib-linux64 -lsystemc -lm -Wl,-rpath,$(SYSTEMC_HOME)/lib-linux64

# 5. لیست فایل‌های سورس (فقط فایل‌های .cpp)
SRCS = main.cpp \
       Penguin.cpp \
       Testbench.cpp \
       EPC_Unit.cpp

# تبدیل لیست فایل‌های cpp به فایل‌های object (.o)
OBJS = $(SRCS:.cpp=.o)

# --- دستورات make ---

all: $(TARGET)

# مرحله لینک کردن نهایی
$(TARGET): $(OBJS)
	@echo "Linking project..."
	$(CXX) -o $@ $(OBJS) $(LDFLAGS)
	@echo "Build successful! Run with: ./$(TARGET)"

# مرحله کامپایل هر فایل به صورت جداگانه
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# دستور پاکسازی فایل‌های ساخته شده
clean:
	rm -f $(OBJS) $(TARGET) *.vcd

.PHONY: all clean