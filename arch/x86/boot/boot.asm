; boot/boot.asm — Der allererste Code, den die CPU ausführt.
;
; GRUB sucht nach einem "Multiboot Header" in den ersten 8KB des Kernels.
; Findet es ihn, springt es zu _start und übergibt uns die Kontrolle.
; Wir sind dann im 32-bit Protected Mode, aber OHNE Stack — den müssen wir
; selbst einrichten, bevor wir C-Code aufrufen können.

; === Multiboot-Konstanten ===
MBOOT_MAGIC    equ 0x1BADB002      ; Magische Zahl — GRUB erkennt uns daran
MBOOT_FLAGS    equ 0x00000003      ; Bit 0: Module align, Bit 1: Speicherinfo
MBOOT_CHECKSUM equ -(MBOOT_MAGIC + MBOOT_FLAGS)   ; Checksumme muss 0 ergeben

section .multiboot                 ; Linker legt diese Section an den Anfang
align 4
    dd MBOOT_MAGIC
    dd MBOOT_FLAGS
    dd MBOOT_CHECKSUM

; === Stack-Speicher (16KB, im BSS-Segment) ===
section .bss
align 16
stack_bottom:
    resb 16384                     ; 16 KB reservieren
stack_top:

; === Einstiegspunkt ===
section .text
global _start
extern kernel_main                 ; In kernel.c definiert

_start:
    ; Stack-Pointer auf das obere Ende des Stacks zeigen lassen
    ; (Stacks wachsen auf x86 nach UNTEN)
    mov esp, stack_top

    ; Multiboot-Infos von GRUB an kernel_main übergeben (calling convention: Stack)
    ; eax = Multiboot-Magic, ebx = Zeiger auf Multiboot-Info-Struct
    push ebx
    push eax

    ; Ab in den C-Code!
    call kernel_main

    ; Falls kernel_main je zurückkehrt (sollte nie passieren): CPU anhalten
.hang:
    cli                            ; Interrupts deaktivieren
    hlt                            ; CPU anhalten
    jmp .hang                      ; Sicherheitsnetz: Endlosschleife
