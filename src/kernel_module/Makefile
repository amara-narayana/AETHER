# Makefile for AETHER Kernel Module

# Target architecture
ARCH ?= arm64
CROSS_COMPILE ?= aarch64-linux-gnu-

# Kernel source directory (adjust path based on your environment)
KSRC ?= /path/to/android-kernel-source

# Module name
obj-m := aether.o

# Source files for the module
aether-y := hide.o network.o utils.o main.o

all:
	make -C $(KSRC) M=$(PWD) ARCH=$(ARCH) CROSS_COMPILE=$(CROSS_COMPILE) modules

clean:
	make -C $(KSRC) M=$(PWD) ARCH=$(ARCH) CROSS_COMPILE=$(CROSS_COMPILE) clean

install:
	sudo insmod aether.ko

uninstall:
	sudo rmmod aether

.PHONY: all clean install uninstall