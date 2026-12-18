ifneq ($(KERNELRELEASE),)

obj-m := interupt.o

else
	KDIR := $(HOME)/Documentos/TPSE2/Praticas/05/buildroot/output/build/linux-6.6
	PWD := $(shell pwd)
	ARCH := arm
	CROSS_COMPILE := /home/herbert/x-tools/arm-tpse2-linux-musleabihf/bin/arm-linux-

default:
	$(MAKE) -C $(KDIR) \
		M=$(PWD) \
		ARCH=$(ARCH) \
		CROSS_COMPILE=$(CROSS_COMPILE) \
		modules
clean:
	$(MAKE) -C $(KDIR) M=$(PWD) clean

endif