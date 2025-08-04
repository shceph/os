#include <string.h>

size_t strlen(const char *str) {
    size_t n = 0;

    while (str[n]) {
        n++;
    }

    return n;
}

void *memcpy(void *dest, const void *src, size_t count) {
    char *d = (char *)dest;
    const char *s = (const char *)src;

    while (count--) {
        *d++ = *s++;
    }

    return dest;
}
