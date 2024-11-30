#include "../lib/clib.h"
#include "String.h"

void reserve(String *str){
    printf("capacity: %zu byte(s)\n", str->capacity);

    if(str->str == NULL){
        str->str = (char*)safe_calloc(str->capacity, sizeof(char));
    } else{
        str->str = (char*)safe_realloc(str->str, str->capacity * sizeof(char));
    }
}

String* CreateString(const char *ch){
    String *str = (String*)safe_calloc(1, sizeof(String));
    str->str = NULL;
    str->length = strlen(ch); // real length = length + 1 '\0'
    str->capacity = (strlen(ch)+1)*2;
    reserve(str);
    strcpy(str->str, ch); // error: str->str = ch -> copy the pointer of ch
    return str;
}

void RemoveString(String **str){
    if(str && *str){
        free((*str)->str);
        free(*str);
        *str=NULL;
    }
}

char begin(String *str){ return str->str[0]; }
char end(String *str){ return str->str[str->length]; } // '\0'

bool empty(String *str){ return str->length == 0; }
bool full(String *str){ return str->length + 1 == str->capacity; }
size_t length(String *str){ return str->length; }

void clear(String *str){ 
    str->capacity = 5;
    str->length = 0;
    free(str->str);
    str->str = (char *)safe_calloc(str->capacity, sizeof(char));
    str->str = "\0";
}

void print(const String *str){
    printf("%s\n", str->str);
}

size_t find(const String *str, const char *ch, const int method){
    switch (method) {
        case _kmp:
            return KMP(str->str, ch);
        case _bm:
            return BM(str->str, ch);
        case _matchA:
            return matchA(str->str, ch);
        case _matchB:
            return matchB(str->str, ch);
        default: // _naive
            perror("choose a match method");
            return -1;
    }
}

size_t find_char(const String *str, const char c){
    size_t i = 0;
    while(i < str->length){
        if(str->str[i] == c){
            return i;
        }
        i++;
    }

    return -1;
}

void DoubleCapacity(String *str){
    str->capacity *= 2;
    reserve(str);
}

void insert(String *str, const size_t pos, char c){
    if(pos <= str->length){
        if(full(str)){
            DoubleCapacity(str);
        }

        size_t len = str->length;
        while(len > pos){
            str->str[len] = str->str[len-1];
            len--;
        }
        str->str[pos] = c;
        str->length++;
    } else{
        perror("OutofRange: insert()\n");
    }
}

void Delete(String *str, const char c){
    size_t i = find_char(str, c);

    if(i < str->length){
        while(i < str->length){
            str->str[i] = str->str[i+1];
            i++;
        }
        str->length--;
    } else if(empty(str)){
        printf("empty string\n");
    } else{
        printf("%c is not in string\n", c);
    }
}

void erase(String *str, size_t begin, size_t end){
    if(empty(str) || begin + 1 > end || end > str->length){
        printf("Nothing can erase!\n");
    } else{
        while(end <= str->length){ // '\0'
            str->str[begin] = str->str[end];
            begin++;
            end++;
        }
        str->length -= (end - begin);
    }
}

void push_back(String *str, char c){
    if(full(str)){
        DoubleCapacity(str);
    }
    str->str[str->length] = c;
    str->length++;
}

char pop_back(String *str){
    char ch = '\0';

    if(empty(str)){
        printf("Nothing can Pop!\n");
    } else{
        ch = str->str[str->length-1];
        str->str[str->length-1] = '\0';
        str->length--;
    }

    return ch;
}

void append(String *str1, char *ch2){ // append char*
    int i=0;
    while(i < strlen(ch2)){
        if(full(str1)){
            DoubleCapacity(str1);
        }

        str1->str[str1->length] = ch2[i];
        str1->length++;
        i++;
    }
}

void appendString(String *str1, String *str2){
    int i=0;
    while(i < str2->length){
        if(full(str1)){
            DoubleCapacity(str1);
        }

        str1->str[str1->length] = str2->str[i];
        str1->length++;
        i++;
    }

}

String* substr(String *str, size_t begin, size_t length){ // [begin, begin+length)
    String *sub = NULL;
    if(empty(str) || length < 1 || begin + length > str->length){
        perror("Nothing can substr()\n");
    } else{
        char *ch = (char *)safe_malloc(length + 1);
        sub = (String *)safe_calloc(1, sizeof(String));

        strncpy(ch, str->str + begin, length);
        sub->str = ch;
        sub->str[length] = '\0';
        sub->length = length;
        sub->capacity = length + 1;
    }

    return sub;
} 

void replace(String *str, size_t begin, size_t length, char *ch){ // [begin, begin+length) and only in valid range
    if(empty(str) || length < 1 || begin + length > str->length || length > strlen(ch)){
        perror("replace() failed\n");
    } else{
        strncpy(&str->str[begin], ch, length);
    }
}
