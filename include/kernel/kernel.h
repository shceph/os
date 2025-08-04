#ifndef KERNEL_H
#define KERNEL_H

typedef struct vga_buff_elem {
    char code;
    char attr;
} vga_buff_elem_t;

#define VGA_TEXT_BUFFER ((vga_buff_elem_t volatile *)0xB8000)

void kclear();
void kprint(const char *);
void process_key(unsigned char);

#endif
