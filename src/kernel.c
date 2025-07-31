#include "kernel.h"

void kernel_main() {
  volatile char *video = (volatile char *)0xB8000; // VGA text buffer
  const char message[] = "Message from C";

  for (int i = 0; i < 80 * 25 * 2; i += 2) {
    video[i] = ' ';
    video[i + 1] = 0x07;
  }

  for (int i = 0; i < sizeof(message); i++) {
    video[i * 2] = message[i];
  }
}
