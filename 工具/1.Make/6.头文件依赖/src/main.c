#include "debug/debug.h"
#include "add/add.h"

int main() {
    debug("hello world");
    int a = add(1, 2);
    printf("%d\n", a);
    return 0;
}
