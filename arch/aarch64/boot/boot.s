/* boot.s - Minimaler ARM64-Bootloader für QEMU virt */

.section .text
.global _start                      // Startpunkt definieren

_start:                             // Startpunkt
    bl initialize_stackpointer      
    bl check_kernel_mode
    bl clear_bss
    bl kernel_main
    b .                             // Endlosschleife

initialize_stackpointer:
    ldr x0, =0x80000000             // Lade Wert 0x80000000 in Register x0
    mov sp, x0                      // Kopiere diesen Wert in Stack Pointer (sp)
    ret

check_kernel_mode:
    mrs x0, CurrentEL               // lese CurrentEL
    lsr x0, x0, #2                  // shift rechts um 2 → isoliere EL-Wert
    cmp x0, #0x1                    // Prüfen, ob EL1 (Kernel-Modus) läuft
    beq already_kernel_mode

set_kernel_mode:
    mov x0, #0x3c5                  // EL1 Kernel-Modus Zustand
    msr SPSR_EL2, x0                // Zustand für EL1 setzen

    adr x0, already_kernel_mode     // Rücksprungadresse
    msr ELR_EL2, x0                 // wohin nach eret
    eret                            // wechsel zu EL1

already_kernel_mode:
    ret                             // zurückkommen, um weiterzugehen

clear_bss:
    adr x0, __bss_start             // Start des BSS-Registers
    adr x1, __bss_end               // Ende des BSS-Registers
    mov x2, #0                      // Null, die überall initialisiert werden soll

bss_loop:
    cmp x0, x1                      // x0 >= x1
    bge bss_done                    // wenn ja, dann springe zu bss_done
    str x2, [x0]                    // schreibe 0 nach Adresse in x0
    add x0, x0, #8                  // Einen Schritt weiter
    b bss_loop

bss_done:
    ret
