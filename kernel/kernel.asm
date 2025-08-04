[BITS 32]

section .data
idt_table:
	times 256 dd 0, 0

idt_descriptor:
	dw 256 * 8 - 1
	dd idt_table

section .text
global _start

extern kmain
extern process_key

_start:
	call setup_idt
	sti
	mov dword [0xB8000], 0x2F4B2F4F
	call kmain

hlt_loop:
	hlt
	jmp hlt_loop

setup_idt:
    ; Initialize PIC (ICW1)
    mov al, 0x11
    out 0x20, al   ; Master PIC
    out 0xA0, al   ; Slave PIC

    ; Remap IRQs to 0x20-0x2F (ICW2)
    mov al, 0x20
    out 0x21, al   ; Master PIC offset = 0x20
    mov al, 0x28
    out 0xA1, al   ; Slave PIC offset = 0x28

    ; Set up cascading (ICW3)
    mov al, 0x04
    out 0x21, al   ; Tell master about slave (IRQ2)
    mov al, 0x02
    out 0xA1, al   ; Tell slave its identity

    ; Set 8086 mode (ICW4)
    mov al, 0x01
    out 0x21, al
    out 0xA1, al

    ; Mask all IRQs except IRQ0 (timer) and IRQ1 (keyboard)
    mov al, 0xFC   ; 11111100 (IRQ0 and IRQ1 unmasked)
    out 0x21, al
    mov al, 0xFF   ; 11111111 (mask all slave IRQs)
    out 0xA1, al

    ; Set IDT entry 32 (IRQ0 — system timer)
    ; IDT entry format:
    ; Bits 0-15: offset[0:15]
    ; Bits 16-31: selector
    ; Bits 32-39: zero
    ; Bits 40-47: flags
    ; Bits 48-63: offset[16:31]
    mov eax, irq0_handler
    mov dx, 0x08 ; code segment selector
    mov word [idt_table + 32 * 8], ax              ; offset low
    mov word [idt_table + 32 * 8 + 2], dx          ; selector
    mov byte [idt_table + 32 * 8 + 4], 0           ; zero
    mov byte [idt_table + 32 * 8 + 5], 0x8E        ; present, ring 0, 32-bit interrupt gate
    shr eax, 16
    mov word [idt_table + 32 * 8 + 6], ax          ; offset high

    mov eax, keyboard_handler
    mov word [idt_table + 33 * 8], ax       ; Offset low (IRQ1 = 0x21)
    mov word [idt_table + 33 * 8 + 2], 0x08 ; Selector (kernel code segment)
    mov byte [idt_table + 33 * 8 + 4], 0
    mov byte [idt_table + 33 * 8 + 5], 0x8E ; Present, ring 0, interrupt gate
    shr eax, 16
    mov word [idt_table + 33 * 8 + 6], ax   ; Offset high

    lidt [idt_descriptor]
    ret

irq0_handler:
    pushad
    ; Acknowledge the interrupt to the PIC
    mov al, 0x20
    out 0x20, al    ; Send EOI to master PIC
    popad
    iret

keyboard_handler:
	pushad
	; in al, 0x60
	; call process_key
    in al, 0x60          ; Read scancode

    ; mov edi, 0xB8000     ; VGA buffer address
    ; mov [edi], al        ; Display scancode at top-left
    ; mov byte [edi + 1], 0x07 ; White-on-black
	
	movzx edi, al
	push eax
	extern dkb_handle_interrupt
	call dkb_handle_interrupt
	add esp, 4

	mov al, 0x20
	out 0x20, al
	popad
	iret

times 512 - ($ - $$) db 0
