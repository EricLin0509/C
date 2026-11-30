#include <stdio.h>

int *px = NULL;

void foo()
{
    printf("foo\n");
    *px = 100;
}

int main() {
    char *str = "Hello World!";
    printf("%s\n", str);

    foo();
    return 0;
}