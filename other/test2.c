#include <stdio.h>
#include <stdlib.h>

// linux/gcc malloc auto init
int main()
{
    char *str = malloc(500 * sizeof(char));
    
    for(int i = 0; i < 51; i++){
        if (str[i] != 0)
        printf("%d\n", str[i]);
    }
}
