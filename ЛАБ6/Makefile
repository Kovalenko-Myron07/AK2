obj-m += hello1.o
obj-m += hello2.o

ccflags-y += -I$(src)/inc
ccflags-y += -g

KDIR ?= $(HOME)/repos/linux-stable

all:
	$(MAKE) -C $(KDIR) M=$(PWD) modules
	cp hello1.ko hello1.ko.unstripped
	cp hello2.ko hello2.ko.unstripped
	$(CROSS_COMPILE)strip -g hello1.ko
	$(CROSS_COMPILE)strip -g hello2.ko

clean:
	$(MAKE) -C $(KDIR) M=$(PWD) clean
	rm -f *.ko.unstripped
