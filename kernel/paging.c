// #include <stdint.h>

// #define KERNEL_START_ADDR  0x10000
// #define LOWER_12_BITS_MASK 0xFFFFFEEE
// #define NUM_ENTRIES        1024

// uint32_t paging_directory[NUM_ENTRIES] __attribute__((aligned(4096)));
// uint32_t paging_table[NUM_ENTRIES] __attribute__((aligned(4096)));

// #define PAG_DIR_FLAGS 0x023
// #define PAG_TAB_FLAGS 0x123

// void init_paging() {
//     paging_directory[0] =
//         ((uint32_t)paging_table & LOWER_12_BITS_MASK) | PAG_DIR_FLAGS;
//     paging_directory[768] =
//         ((uint32_t)paging_table & LOWER_12_BITS_MASK) | PAG_DIR_FLAGS;

//     for (uint32_t i = 0; i < NUM_ENTRIES; ++i) {
//         paging_table[i] = (KERNEL_START_ADDR + (i * 0x1000)) | PAG_TAB_FLAGS;
//     }

//     asm volatile("mov %0, %%cr3\n\t"
//                  "mov %%cr0, %%eax\n\t"
//                  "or $0x80000001, %%eax\n\t"
//                  "mov %%eax, %%cr0"
//                  :
//                  : "r"(paging_directory)
//                  : "%eax", "memory");
// }
