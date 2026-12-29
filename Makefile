CC ?= gcc
CFLAGS ?= -Wall -Wextra -O2
LDLIBS ?= -lncurses

TARGET = huisstijl
SOURCE = huisstijl.c

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(SOURCE)
	$(CC) $(CFLAGS) -o $@ $< $(LDLIBS)

clean:
	$(RM) $(TARGET)
