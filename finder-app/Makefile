SRC := writer.c
TARGET = writer
OBJS := $(SRC:.c=.o)

#ARCH ?= armv9.4-a
CFLAGS += -Wall -O3 -Os -g #-march=$(ARCH)
LDFLAGS += -Wl,-Map=$(TARGET).map
#INCLUDES += -I./include

CROSS_COMPILE ?= 
CC = $(CROSS_COMPILE)gcc
CXX = $(CROSS_COMPILE)g++
AS = $(CROSS_COMPILE)as
LD = $(CROSS_COMPILE)ld
AR = $(CROSS_COMPILE)ar
OBJCOPY = $(CROSS_COMPILE)objcopy
OBJDUMP = $(CROSS_COMPILE)objdump

all: $(TARGET)

$(TARGET) : $(OBJS)
	$(CC) $(CFLAGS) $(INCLUDES) $(OBJS) -o $(TARGET) $(LDFLAGS)

clean:
	-rm -f *.o $(TARGET) *.elf *.map
