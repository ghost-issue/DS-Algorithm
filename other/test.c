#include <stdio.h>

#define typeof(x)                                                              \
  _generic((x), \
    int*: "int*", \
    int: "int", \
    float: "float", \
    double: "double", \
    char*: "char*", \
    default: "unknown")

void print_type_of(void *var, const char *type) {
  printf("The type is: %s\n", type);
}

void double_array(int *a, int len) {
  for (int i = 0; i < len; i++) {
    a[i] *= 2;
  }
}

int my_strlen(char *s){
    int count = 0;

    while(s[count] != '\0')
        count++;

    return count;
}

int main() {
  int a[5] = {11, 22, 33, 44, 55};
  int *p;
  p = a;

  printf("%p\n", p);
  printf("%p\n", &a);
  printf("%p\n", &a[0]);

  double_array(a, 5);
  for (int i = 0; i < 5; i++)
    printf("%d\n", a[i]);

  char *s = "Hello, world!";
  char t[] = "Hello, again!";
    
    printf("%d\n", s[13]);
    printf("%d\n", my_strlen(s));
}
