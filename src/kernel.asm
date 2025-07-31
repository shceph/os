[BITS 32]

section .text
global _start

extern kernel_main

_start:
	call kernel_main
	hlt
	jmp $

times 512 - ($ - $$) db 0
