#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// typeof C11
#define typeof(x)\
  _generic((x), \
    int*: "int*", \
    int: "int", \
    float: "float", \
    float*: "float*", \
    double: "double", \
    double*: "double*", \
    char: "char", \
    char*: "char*", \
    default: "unknown")

void print_type_of(void *var, const char *type) {
  printf("The type is: %s\n", type);
}

//Dynamic Array
#define MAXSIZE 30
typedef int ElemType;
typedef struct{
    ElemType data[MAXSIZE];
    int length;
}Sqlist;

void InitList(Sqlist *l){
    l->length = 0;
}
bool isEmpty(Sqlist l);
void Clear(Sqlist *l);
int GetElem(Sqlist l, int n);
bool Find(Sqlist l, int x);
void Insert(Sqlist *l, int n, int elem);
int Delete(Sqlist *l, int n);
int getLength(Sqlist l);

int main(){
    Sqlist l;
    InitList(&l);    
}
