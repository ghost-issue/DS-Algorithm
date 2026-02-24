#include <stdio.h>
#include <stdlib.h>

#define TYPEOF(X) _Generic((X),\
        int*: printf("int* "), \
        char*: printf("char* ")\
        )

int main(void){
    int a = 10;
    int *b = &a;

    TYPEOF(b);

    printf("%d\n", *b);
}
