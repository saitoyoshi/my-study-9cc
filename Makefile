CFLAGS=-std=c11 -g -static
SRCS   = $(filter-out 9cc.c a.c b.c c.c,$(wildcard *.c))
OBJS=$(SRCS:.c=.o)
9cc: $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

$(OBJS): 9cc.h

test: 9cc
	./test.sh

clean:
	rm -f 9cc *.o *~ tmp*

.PHONY: test clean
