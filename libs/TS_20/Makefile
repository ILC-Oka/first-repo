CFLAGS := -I../nsv3api -I../FgwLinux/Release/include_link -I../FgwLinux/Source/NSP/CPU_UNIT -Wall -O2 -DNB_V1 -g3

SRCS := gpio.c TS_20.c ../nsv3api/register.c
OBJS := $(SRCS:.c=.o)
TARGET := getnsmodel

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(OBJS) -o $@

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)