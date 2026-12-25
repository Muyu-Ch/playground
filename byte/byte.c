#include <stdio.h>

// 打印一个字节的 8 位二进制
void print_byte_bin(unsigned char b) {
    for (int i = 7; i >= 0; i--) {
        putchar( (b & (1 << i)) ? '1' : '0' );
    }
}

// 打印一块内存的全部字节
void print_memory(const void *p, size_t len) {
    const unsigned char *buf = p;
    for (size_t i = 0; i < len; i++) {
        printf("byte[%zu] = 0x%02x  ", i, buf[i]);
        print_byte_bin(buf[i]);
        putchar('\n');
    }
}

int main(void) {
    int a = 0x12345678;
    printf("=== int a ===\n");
    print_memory(&a, sizeof(a));

    double d = 3.14;
    printf("\n=== double d ===\n");
    print_memory(&d, sizeof(d));
    return 0;
}

