#include <kernel/kernel.h>

void kclear() {
    for (int i = 0; i < 80 * 25; ++i) {
        VGA_TEXT_BUFFER[i].code = ' ';
        VGA_TEXT_BUFFER[i].attr = 0x07;
    }
}

void kprint(const char *str) {
    for (int i = 0; str[i] != '\0'; ++i) {
        VGA_TEXT_BUFFER[i].code = str[i];
        VGA_TEXT_BUFFER[i].attr = 0x07;
    }
}

static inline void halt() { asm("hlt"); }

void kmain() {
    kclear();
    kprint("a msg from kprint()");

    while (1) {
        halt();
    }
}
