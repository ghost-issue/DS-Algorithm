#include <stdio.h>
#include <stdlib.h>

typedef struct{
    char *name;
    float speed;
}CPU;

int compar(const void *elem1, const void *elem2){
    const CPU *cpu1 = elem1;
    const CPU *cpu2 = elem2;

    if (cpu1->speed > cpu2->speed)
        return 1;
    else if (cpu1->speed < cpu2->speed)
        return -1;
    else
        return 0;
}

int main(void){
    CPU a[4] = {
        {.name = "AMD R7 1700", .speed = 3.0},
        {.name = "Intel i7 12500", .speed = 4.0},
        {.name = "GreenArray GA144", .speed = 4.3},
        {.name = "Nvidia CPU?", .speed = 5.5},
    };

    qsort(a, 4, sizeof(CPU), compar);

    for(int i = 0; i < 4; i++)
        printf("%f: %s\n", a[i].speed, a[i].name);
}
