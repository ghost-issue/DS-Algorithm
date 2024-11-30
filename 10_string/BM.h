#ifndef BM_H
#define BM_H
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <stddef.h>

size_t BM(const char *, const char *);
size_t checkBC(const char *, size_t, const char *);
size_t* buildBC(const char *); // build Bad Char Shift Table
size_t* buildSS(const char *);
size_t* buildGS(const char *); // build Good Suffix

#endif
