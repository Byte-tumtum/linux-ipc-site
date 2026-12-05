CC      ?= gcc
CFLAGS  ?= -Wall -Wextra -g -O2 -std=gnu11
LDLIBS  ?= -lrt

BINS = uds_server uds_client mq_recv mq_send shm_write shm_read \
       sig_catch tcp_server tcp_client

all: $(BINS)

%: %.c
	$(CC) $(CFLAGS) -o $@ $< $(LDLIBS)

uds: uds_server uds_client

mq: mq_recv mq_send

shm: shm_write shm_read

clean:
	rm -f $(BINS) /tmp/uds_sum.sock

.PHONY: all clean uds mq shm
