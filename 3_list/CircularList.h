#ifndef CircularList_H
#define CircularList_H

#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include "../lib/clib.h"

// type of data
typedef enum{
    _int,
    _float,
    _double,
    _char,
    _string,
    _unknown,
} DataType;

#define _pop_back(type, ls) ((type*)pop_back(ls))
#define _pop_front(type, ls) ((type*)pop_front(ls))

typedef struct Node{
    void* data;
    size_t size;
    struct Node* next; // Node* next
} Node;

typedef struct CircularList{
    Node* head; // head->data is empty
    Node* rear;
    DataType type;
} CircularList;


void init(CircularList** ls, DataType type);
void clear(CircularList *ls);
void destroy(CircularList **ls);
bool empty(const CircularList *ls);
void print(const Node *node, DataType type);
void printList(const CircularList *ls);
void push_front(CircularList *ls, void *x, size_t size);
void push_back(CircularList *ls, void *x, size_t size);
void* pop_back(CircularList *ls);
void* pop_front(CircularList *ls);
void Delete(CircularList *ls, void *x);
void append(CircularList *ls1, CircularList *ls2);
void reverse(CircularList *ls);
void* Cast(DataType type, void* ptr);
#endif
