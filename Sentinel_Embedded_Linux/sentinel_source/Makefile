
CC = gcc
CFLAGS = -Wall -Wextra -O2


TARGET = sentinel
OBJS = server.o monitor.o logger.o


all: $(TARGET)


$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)


clean:
	rm -f *.o $(TARGET)
