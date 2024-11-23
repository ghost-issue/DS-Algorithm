BIN = a.out

all: $(BIN)

# .o: object file .a: archive(like lib)
clean: 
	rm -f *.o *.a

$(BIN): testCircularList.c CircularList.c ../lib/clib.c ../lib/unity.c
	gcc testCircularList.c CircularList.c ../lib/clib.c ../lib/unity.c
