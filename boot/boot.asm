[BITS 16]
[ORG 0x7C00]

CODE_OFFSET equ 0x8
DATA_OFFSET equ 0x10

KERNEL_LOAD_SEG equ 0x1000
KERNEL_START_ADDR equ 0x10000

global start

start:
	cli ;Clear interrupts
	mov ax, 0x00
	mov ds, ax
	mov es, ax
	mov ss, ax
	mov sp, 0x7C00
	sti ;Enable interrupts

	;Load kernel
	mov bx, KERNEL_LOAD_SEG
	mov dh, 0x00
	mov dl, 0x80
	mov cl, 0x02
	mov ch, 0x00
	mov ah, 0x02
	mov al, 0x8
	int 0x13

	jc disk_read_error

load_protected_mode:
	cli
	lgdt[gdt_descriptor]
	mov eax, cr0
	or al, 1
	mov cr0, eax
	jmp CODE_OFFSET:protected_mode_main

disk_read_error:
	hlt

;GDT implementation

gdt_start:
	dd 0x0
	dd 0x0

	;Code segment descriptor
	dw 0xFFFF		;Limit
	dw 0x0000		;Base
	db 0x00			;Base
	db 0b10011010	;Access byte
	db 0b11001111	;Flags
	db 0x00			;Base

	;Data segment descriptor
	dw 0xFFFF		;Limit
	dw 0x0000		;Base
	db 0x00			;Base
	db 0b10010010	;Access byte
	db 0b11001111	;Flags
	db 0x00			;Base

gdt_end:

gdt_descriptor:
	dw gdt_end - gdt_start - 1 ;Sizeof GDT -1
	dd gdt_start

[BITS 32]
protected_mode_main:
	mov eax, DATA_OFFSET
	mov ds, ax
	mov es, ax
	mov fs, ax
	mov ss, ax
	mov gs, ax
	mov ebp, 0x9C00 ;Stack position, far enough from 0x7C00 (where are bootloader starts) not to cause overflow
	mov esp, ebp
	
	in al, 0x92
	or al, 2
	out 0x92, al

	jmp CODE_OFFSET:KERNEL_LOAD_SEG

times 510 - ($ - $$) db 0

dw 0xAA55
