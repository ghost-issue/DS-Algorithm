#ifndef String_H
#define String_H

#include <stdbool.h>
#include <string.h>
#include "../lib/clib.h"
#include "KMP.h"
#include "BM.h"
#include "Naive.h"

typedef struct {
    size_t capacity;
    size_t length;
    char *str; // end of struct, why?
} String;

enum str_detected {
    _kmp,
    _bm,
    _matchA,
    _matchB,
};

// features
void reserve(String *str);
String* CreateString(const char *ch);
void RemoveString(String **str);
char begin(String *str);
char end(String *str);
bool empty(String *str);
bool full(String *str);
size_t length(String *str);
void clear(String *str); 
void print(const String *str);
size_t find(const String *str, const char *ch, const int method);
size_t find_char(const String *str, const char c);
void DoubleCapacity(String *str);
void insert(String *str, const size_t pos, char c);
void Delete(String *str, const char c);
void erase(String *str, size_t begin, size_t end); // [begin ,end)
void push_back(String *str, char c);
char pop_back(String *str);
void append(String *str1, char * ch2);
void appendString(String *str1, String *str2);
String* substr(String *str, size_t begin, size_t end); // [begin, begin+length)
void replace(String* str, size_t begin, size_t length, char *ch); // [begin, begin+length)

#endif
