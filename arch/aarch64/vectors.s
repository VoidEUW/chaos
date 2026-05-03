/* exceptions.s - Exception Verarbeitung für ChaOS */

.align 11                           // Richte die nächste Operation auf 2048 Byte aus
.global vector_table                // Nach außen verfügbar machen

vector_table:
    // Offset 0x000: Sync, SP_EL0
    b .                             // Nicht fertig, sollte nicht hier landen
    .balign 128

    // Offset 0x080: IRQ, SP_EL0
    b .                             // Nicht fertig, sollte nicht hier landen
    .balign 128

    // Offset 0x100: FIQ, SP_EL0
    b .                             // Nicht fertig, sollte nicht hier landen
    .balign 128

    // Offset 0x180: SError, SP_EL0
    b .                             // Nicht fertig, sollte nicht hier landen
    .balign 128

    // Offset 0x200: Sync, SP_EL1
    stp x0, x1, [sp, #-16]!         // Ein paar Speichern, dann 2 Blöcke weiter
    stp x2, x3, [sp, #-16]!         // Ein paar Speichern, dann 2 Blöcke weiter
    stp x4, x5, [sp, #-16]!         // Ein paar Speichern, dann 2 Blöcke weiter
    stp x6, x7, [sp, #-16]!         // Ein paar Speichern, dann 2 Blöcke weiter

    bl sync_handler                 // C-CODE ausführen: Sync-Handler aufrufens

    // Register wiederherstellen machen wir falsch herum, weil der Pointer ganz hinten ist
    ldp x6, x7, [sp], #16           // Umkehroperation zu Store Pair (stp)
    ldp x4, x5, [sp], #16           // Wir stellen den Registerzustand wieder her, damit
    ldp x3, x2, [sp], #16           // der unterbrochene Code nicht zerstört wird
    ldp x1, x0, [sp], #16           // Dadurch rechnet der Code nicht mit falschen Werten
    eret                            // Zurück zum unterbrochenen Code
    .balign 128                     // int x = 5    <- liegt in x0
                                    // INTERRUPT
                                    // x = x + 1    <- erwartet noch, dass x in x0 ist
                                    

    // Offset 0x280: IRQ, SP_EL1
    b .                             // Nicht fertig, sollte nicht hier landen
    .balign 128

    // Offset 0x300: FIQ, SP_EL1
    b .                             // Nicht fertig, sollte nicht hier landen
    .balign 128

    // Offset 0x380: SError, SP_EL1
    b .                             // Nicht fertig, sollte nicht hier landen
    .balign 128

    // Offset 0x400: Sync, niedrigerer EL, AArch64
    b .
    .balign 128

    // Offset 0x480: IRQ, niedrigerer EL, AArch64
    b .
    .balign 128

    // Offset 0x500: FIQ, niedrigerer EL, AArch64
    b .
    .balign 128

    // Offset 0x580: SError, niedrigerer EL, AArch64
    b .
    .balign 128