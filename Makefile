CC = gcc
BINARY = bin
FLAGS = -Wall -Wextra -O3 -DDEBUG

all: $(BINARY)

$(BINARY) : main.c utils.c
	$(CC) main.c utils.c -o $(BINARY) $(FLAGS) -lraylib -lGL -lm -lpthread -ldl -lrt -lX11	

run:
	./bin

clean:
	rm -rf bin