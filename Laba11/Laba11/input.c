#include <stdio.h>

void modify_value(int *ptr) {
    if (ptr != 0) {
        *ptr = 100;
    }
}

int main() {
    int value = 10;
    int *p = &value;
    char *message = "Hello, identifier test!";
    
    while (value < 50) {
        value++;
    }
    
    modify_value(p);
    printf("%s Value: %d\n", message, value);
    
    return 0;
}