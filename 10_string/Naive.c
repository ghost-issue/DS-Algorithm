#include "Naive.h"

size_t matchA(const char *str1, const char *str2){
    if(strlen(str1) < strlen(str2)){
        printf("%s is longer then %s", str2, str1);
        return -1;
    } else{
        size_t n=strlen(str1), m=strlen(str2);
        size_t i=0, j=0;

        for(i = 0; i < n - m + 1; i++){
            for(j = 0; j < m; j++){
                if(str1[i+j] != str2[j]){
                    break;
                }
            }

            if(j == m){
                return i;
            }
        }
        return -1;
    }
}

size_t matchB(const char *str1, const char *str2){
    if(strlen(str1) < strlen(str2)){
        printf("%s is longer then %s", str2, str1);
        return -1;
    } else{
        size_t n=strlen(str1), m=strlen(str2);
        size_t i=0, j=0;

        while(i < n && j < m){
            if(str1[i] == str2[j]){
                i++;
                j++;
            } else{
                i -= (j - 1);
                j = 0;
            }
        }

        return j == m ? i-j : -1;
    }
}
