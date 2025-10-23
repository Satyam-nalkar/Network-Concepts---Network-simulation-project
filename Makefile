CC = gcc
CFLAGS = -Wall

all: network_sim

network_sim: MS2412_main.o MS2412_fun.o
	$(CC) $(CFLAGS) -o network_sim MS2412_main.o MS2412_fun.o

MS2412_main.o: MS2412_main.c MS2412_fun.h MS2412_param.h
	$(CC) $(CFLAGS) -c MS2412_main.c

MS2412_fun.o: MS2412_fun.c MS2412_fun.h MS2412_param.h
	$(CC) $(CFLAGS) -c MS2412_fun.c

clean:
	rm -f *.o network_sim


