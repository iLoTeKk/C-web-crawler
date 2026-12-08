CC      = gcc
CFLAGS  = -Wall -Wextra -I/usr/include/libxml2
LDFLAGS = -lcurl -lxml2

SRCS    = main.c crawl.c parse.c web.c stack.c queue.c
OBJS    = $(SRCS:.c=.o)
TARGET  = crawler

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(TARGET) $(LDFLAGS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

debug: CFLAGS += -g -fsanitize=address,undefined
debug: LDFLAGS += -fsanitize=address,undefined
debug: clean $(TARGET)

clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all debug clean
