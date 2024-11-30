BIN = a.out

all: $(BIN)

# .o: object file .a: archive(like lib)
clean: 
	rm -f *.o *.a

$(BIN): testStr.c String.c ../lib/clib.c ../lib/unity.c Naive.c KMP.c BM.c
	gcc -g testStr.c String.c ../lib/clib.c ../lib/unity.c Naive.c KMP.c BM.c
#
#testStr.o: testStr.c String.h ../lib/unity.h
#	gcc -c testStr.c
#
#String.o: String.c String.h ../lib/clib.h Naive.h
#	gcc -c String.c
#
#../lib/clib.o: ../lib/clib.c ../lib/clib.h
#	gcc -c clib.c
#
#../lib/unity.o: ../lib/unity.c ../lib/unity.h ../lib/unity_internals.h
#	gcc -c unity.c
#
#Naive.o: Naive.c Naive.h
#	gcc -c Naive.c
