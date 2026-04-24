; kernel/idt_asm.asm — ISR und IRQ Stubs in Assembly
;
; Warum brauchen wir ASM hier?
; Die C-Funktion isr_handler() braucht einen vollständigen CPU-Snapshot.
; Das kann nur Assembly zuverlässig aufbauen: register sichern, Segment-Register
; setzen, C aufrufen, alles wiederherstellen, und mit IRET zurückspringen.
;
; IRET stellt EIP, CS und EFLAGS aus dem Stack wieder her —
; das ist der einzige korrekte Weg, einen Interrupt zu verlassen.

extern isr_handler    ; In kernel/idt.c definiert
extern irq_handler    ; In kernel/idt.c definiert

; Makro für ISRs ohne Fehlercode (CPU schiebt keinen Fehlercode auf den Stack)
; Wir schieben 0 als Dummy-Fehlercode, damit der Stack-Frame einheitlich ist.
%macro ISR_NOERR 1
global isr%1
isr%1:
    cli
    push byte 0         ; Dummy-Fehlercode
    push byte %1        ; Interrupt-Nummer
    jmp isr_common_stub
%endmacro

; Makro für ISRs MIT Fehlercode (CPU hat Fehlercode bereits gepusht)
%macro ISR_ERR 1
global isr%1
isr%1:
    cli
    push byte %1        ; Interrupt-Nummer
    jmp isr_common_stub
%endmacro

; Makro für IRQs (Hardware-Interrupts vom PIC)
%macro IRQ 2
global irq%1
irq%1:
    cli
    push byte 0
    push byte %2        ; Globale Interrupt-Nummer (32 + IRQ-Nummer)
    jmp irq_common_stub
%endmacro

; === CPU-Exceptions (0-31) ===
; Exceptions 8, 10, 11, 12, 13, 14, 17 haben einen Fehlercode
ISR_NOERR 0    ; Division by Zero
ISR_NOERR 1    ; Debug
ISR_NOERR 2    ; Non-Maskable Interrupt
ISR_NOERR 3    ; Breakpoint
ISR_NOERR 4    ; Overflow
ISR_NOERR 5    ; Bound Range Exceeded
ISR_NOERR 6    ; Invalid Opcode
ISR_NOERR 7    ; Device Not Available
ISR_ERR   8    ; Double Fault (mit Fehlercode)
ISR_NOERR 9    ; Coprocessor Segment Overrun
ISR_ERR   10   ; Invalid TSS
ISR_ERR   11   ; Segment Not Present
ISR_ERR   12   ; Stack-Segment Fault
ISR_ERR   13   ; General Protection Fault
ISR_ERR   14   ; Page Fault
ISR_NOERR 15   ; Reserved
ISR_NOERR 16   ; x87 FPU Error
ISR_ERR   17   ; Alignment Check
ISR_NOERR 18   ; Machine Check
ISR_NOERR 19   ; SIMD FP Exception
ISR_NOERR 20
ISR_NOERR 21
ISR_NOERR 22
ISR_NOERR 23
ISR_NOERR 24
ISR_NOERR 25
ISR_NOERR 26
ISR_NOERR 27
ISR_NOERR 28
ISR_NOERR 29
ISR_NOERR 30
ISR_NOERR 31

; === Hardware-IRQs (PIC → INT 32-47) ===
IRQ  0, 32   ; Timer (PIT)
IRQ  1, 33   ; Keyboard
IRQ  2, 34   ; Cascade (Slave-PIC)
IRQ  3, 35   ; COM2
IRQ  4, 36   ; COM1
IRQ  5, 37   ; LPT2
IRQ  6, 38   ; Floppy
IRQ  7, 39   ; LPT1
IRQ  8, 40   ; RTC
IRQ  9, 41   ; Frei
IRQ 10, 42   ; Frei
IRQ 11, 43   ; Frei
IRQ 12, 44   ; PS/2 Maus
IRQ 13, 45   ; FPU / Coprocessor
IRQ 14, 46   ; Primary ATA
IRQ 15, 47   ; Secondary ATA

; === Gemeinsamer Stub: alle Register sichern, C aufrufen, wiederherstellen ===
isr_common_stub:
    pusha               ; Sichert EAX, ECX, EDX, EBX, ESP, EBP, ESI, EDI
    mov ax, ds
    push eax            ; Data Segment sichern

    ; Kernel-Data-Segment laden (Descriptor 2 in GDT = 0x10)
    mov ax, 0x10
    mov ds, ax
    mov es, ax
    mov fs, ax
    mov gs, ax

    push esp            ; Zeiger auf den Stack-Frame = regs_t* für C-Funktion
    call isr_handler
    add esp, 4          ; Parameter vom Stack räumen

    pop eax             ; Data Segment wiederherstellen
    mov ds, ax
    mov es, ax
    mov fs, ax
    mov gs, ax

    popa                ; Alle Register wiederherstellen
    add esp, 8          ; int_no und err_code vom Stack räumen
    iret                ; EIP, CS, EFLAGS wiederherstellen und zurückspringen

irq_common_stub:
    pusha
    mov ax, ds
    push eax

    mov ax, 0x10
    mov ds, ax
    mov es, ax
    mov fs, ax
    mov gs, ax

    push esp
    call irq_handler
    add esp, 4

    pop eax
    mov ds, ax
    mov es, ax
    mov fs, ax
    mov gs, ax

    popa
    add esp, 8
    iret
