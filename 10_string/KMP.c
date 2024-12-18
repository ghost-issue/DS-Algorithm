#include "KMP.h"
#include "../lib/clib.h"

size_t KMP(const char *str1, const char *str2) {
    if (strlen(str1) < strlen(str2)) {
        printf("%s is longer then %s", str2, str1);
        return -1;
    } else {
        size_t i = 0, j = 0;
        size_t n = strlen(str1), m = strlen(str2);
        size_t *next = buildNext(str2);

        while (i < n && j < m) {
            if (str1[i] == str2[j]) {
                i++;
                j++;
            } else if(j > 0){
                j = next[j-1];
            } else{
                j = 0;
                i++;
            }
        }

        free(next);
        return j == m ? i - j : -1;
    }
}

size_t *buildNext(const char *sub) { // essential point: prefix length
    size_t m = strlen(sub);
    size_t i = 1, prefix_len = 0;
    size_t *next = NULL;
    if(m > 0)
        next = (size_t *)safe_calloc(m, sizeof(size_t)); // next[0] = 0

    while (i < m) {
        if (sub[prefix_len] == sub[i]) {
            prefix_len++;
            next[i] = prefix_len;
            i++;
        } else if (prefix_len > 0) {
            prefix_len = next[prefix_len - 1];
        } else{
            i++;
        }
    }

    return next;
}
