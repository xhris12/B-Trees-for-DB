CC = gcc
CFLAGS = -I ./include/ -O2 -g
LDFLAGS = -L ./lib/ -Wl,-rpath,./lib/
LIBS = -lbf

SRC = ./src/record.c ./src/bp_file.c ./src/bp_datanode.c ./src/bp_indexnode.c
OBJ = $(patsubst ./src/%.c, ./bin/%.o, $(SRC))

all: bplus_main

./bin:
	mkdir -p ./bin

./bin/%.o: ./src/%.c | ./bin
	$(CC) $(CFLAGS) -c $< -o $@

bplus_main: $(OBJ) ./examples/bp_main.c | ./bin
	@echo "Linking bplus_main ..."
	$(CC) $(CFLAGS) $(LDFLAGS) ./examples/bp_main.c $(OBJ) $(LIBS) -o ./build/bplus_main

clean:
	rm -f ./bin/*.o ./build/bplus_main
