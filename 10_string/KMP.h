#ifndef KMP_H
#define KMP_H
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <stddef.h>

size_t KMP(const char *, const char *);
size_t* buildNext(const char *);

#endif
