#include <stdio.h>
#include <string.h>

int global_var = 100;

int main(int argc, char *argv[]) {
    if (argc < 1) return 1;

    if (strcmp(argv[1], "Password") == 0)
        printf("Welcome!\n");
    else
        printf("Wrong password, try again!\n");
    
    return 0;
}