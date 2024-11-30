#include "BM.h"
#include "../lib/clib.h"
#include <stdlib.h>
#include <string.h>
#include <strings.h>

size_t BM(const char *str1, const char *str2){
    if(strlen(str1) < strlen(str2)){
        printf("%s is longer then %s", str2, str1);
        return -1;
    } else{
        size_t n=strlen(str1), m=strlen(str2);
        size_t i=0, j=m;

        while(i < n - m + 1){
            for(j = m; j > 0;){
                j--;
                if(str1[i+j] != str2[j]){
                    i = i + j - checkBC(str2, j, &str1[i+j]);
                    break;
                }
            }

            if(j == 0){
                return i;
            }
        }
        return -1;
    }
}

size_t checkBC(const char *sub, size_t index, const char *ch){ // bad char index
    for(int i = index; i >= 0; i--){
        if(sub[i] == *ch){ // match bad char
            return i;
        }
    }

    return -1;
}

size_t* buildBC(const char *sub){ // build Bad Char Shift Table
    size_t m = strlen(sub);
    size_t *bc = (size_t*)safe_calloc(256, sizeof(size_t));

    for(size_t i = 0; i < m; i++){
        bc[(int)sub[i]] = i;
    }

    return bc;
}

size_t* buildSS(const char *sub){
}

size_t* buildGS(const char *sub){ // build Good Suffix
}
