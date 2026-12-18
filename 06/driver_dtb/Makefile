ifneq ($(KERNELRELEASE),)

obj-m := param_driver.o

else
	KDIR := $(HOME)/Documentos/TPSE2/Praticas/05/buildroot/output/build/linux-6.6/arch/arm/boot/dts/ti/omap/am335x-boneblack-custom.dts
	PWD := $(shell pwd)
	ARCH := arm
	CROSS_COMPILE := /home/herbert/x-tools/arm-tpse2-linux-musleabihf/bin/arm-linux-
	dtb-$(CONFIG_SOC_AM33XX) += am335x-boneblack-custom.dtb
default:
	$(MAKE) -C $(KDIR) \
		M=$(PWD) \
		ARCH=$(ARCH) \
		CROSS_COMPILE=$(CROSS_COMPILE) \
		modules
clean:
	$(MAKE) -C $(KDIR) M=$(PWD) clean

endif