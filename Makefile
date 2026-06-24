PWD := $(shell pwd)
KERNEL_DIR ?= /lib/modules/$(shell uname -r)/build

DRV_NAME := kernel_stack
DRV_NAME_TEST := kernek_stack_test

obj-m := $(DRV_NAME).o
$(DRV_NAME)-y := src/main.o src/sysfs.o lib/stack.o lib/stack_ops.o
ccflags-y := -I ./inc -I./lib/inc

obj-m += $(DRV_NAME_TEST).o
$(DRV_NAME_TEST)-y += lib/test/stack_test.o lib/stack.o lib/stack_ops.o

SRC_DIR := $(PWD)
BUILD_DIR := $(SRC_DIR)/build

.PHONY: build run remove install uninstall clean

build:
	$(MAKE) -C $(KERNEL_DIR) M=$(PWD) KBUILD_EXTMOD_OUTPUT=$(BUILD_DIR) modules

run:
	sudo insmod $(BUILD_DIR)/$(DRV_NAME).ko
	sudo insmod $(BUILD_DIR)/$(DRV_NAME_TEST).ko

remove:
	sudo rmmod $(BUILD_DIR)/$(DRV_NAME).ko
	sudo rmmod $(BUILD_DIR)/$(DRV_NAME_TEST).ko

install:
	cp $(BUILD_DIR)/$(DRV_NAME).ko /lib/modules/$(shell uname -r)	
	depmod -a	
	modprobe $(DRV_NAME)

uninstall:
	modprobe -r $(DRV_NAME)		
	rm /lib/modules/$(shell uname -r)/$(DRV_NAME).ko
	depmod -a

clean:
	$(MAKE) -C $(KERNEL_DIR) M=$(PWD) KBUILD_EXTMOD_OUTPUT=$(BUILD_DIR) clean	
	rm -rf $(BUILD_DIR)