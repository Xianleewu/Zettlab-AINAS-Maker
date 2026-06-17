CC ?= cc
CFLAGS += -Wall -Wextra -O2
LDLIBS += $(shell pkg-config --libs libdrm)
CPPFLAGS += $(shell pkg-config --cflags libdrm)

all: kms-panel-demo

kms-panel-demo: kms_panel_demo.c
	$(CC) $(CPPFLAGS) $(CFLAGS) -o $@ $< $(LDLIBS)

clean:
	rm -f kms-panel-demo

.PHONY: all clean

