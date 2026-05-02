Hier ist dein **ARM64-Assembler-Lexikon** als Markdown-Referenz, speziell für **Bootloader-Entwicklung** (bare-metal, QEMU/Raspberry Pi). Ich habe die wichtigsten Befehle mit **Syntax, Beispielen und Erklärungen** für ARM64 (AArch64) zusammengestellt.

---

---
# 📚 ARM64 Assembler Lexikon für Bootloader-Entwicklung
*Fokus: Bare-Metal, QEMU `virt`, Raspberry Pi 4/5 (AArch64)*

---
## 🔹 **1. Grundlegende Konzepte**

### **Register**
| Register | Rolle | Alias | Beispiel |
|----------|-------|-------|----------|
| `x0`–`x30` | Allgemeine 64-Bit-Register | – | `mov x0, #1` |
| `w0`–`w30` | Allgemeine 32-Bit-Register (untere 32 Bit von `x0`–`x30`) | – | `mov w0, #1` |
| `x29` | Frame Pointer | `fp` | `mov fp, sp` |
| `x30` | Link Register (Rücksprungadresse) | `lr` | `ret` (≡ `ret x30`) |
| `x31` | Stack Pointer | `sp` | `mov sp, x0` |
| `pc` | Program Counter | – | `b .` (Endlosschleife) |
| `xzr` | Zero Register (immer 0) | – | `mov x0, xzr` |

**Hinweis:**
- `xN` = 64-Bit, `wN` = 32-Bit (z. B. `x0` = 64-Bit, `w0` = untere 32 Bit von `x0`).
- `sp`, `lr`, `fp` sind **Aliase** für `x31`, `x30`, `x29`.

---
## 🔹 **2. Wichtige Befehle**

### **📌 Datenübertragung**
| Befehl | Syntax | Beispiel | Beschreibung |
|--------|--------|----------|--------------|
| `mov` | `mov <Ziel>, <Quelle>` | `mov x0, #42` | Kopiert Wert in Register (Immediate oder Register) |
| | | `mov x1, x0` | Kopiert `x0` nach `x1` |
| `movz` | `movz <Ziel>, #<Wert>, <Shift>` | `movz x0, #0x1234, lsl #0` | Lädt 16-Bit-Wert in Register (mit Shift) |
| `movk` | `movk <Ziel>, #<Wert>, <Shift>` | `movk x0, #0x5678, lsl #16` | Setzt 16-Bit-Block in Register (für 32/64-Bit-Werte) |
| `ldr` | `ldr <Ziel>, [<Adresse>]` | `ldr x0, [x1]` | Lädt 64-Bit-Wert aus Speicher |
| | | `ldr w0, [x1]` | Lädt 32-Bit-Wert aus Speicher |
| `ldrb` | `ldrb <Ziel>, [<Adresse>]` | `ldrb w0, [x1]` | Lädt **1 Byte** aus Speicher |
| `ldrh` | `ldrh <Ziel>, [<Adresse>]` | `ldrh w0, [x1]` | Lädt **2 Bytes** (Halfword) |
| `str` | `str <Quelle>, [<Adresse>]` | `str x0, [x1]` | Speichert 64-Bit-Wert im Speicher |
| `strb` | `strb <Quelle>, [<Adresse>]` | `strb w0, [x1]` | Speichert **1 Byte** im Speicher |
| `adrp` | `adrp <Ziel>, <Symbol>@PAGE` | `adrp x0, msg@PAGE` | Lädt **Seitenbasisadresse** (für 64-Bit-Adressen) |
| `add` | `add <Ziel>, <Op1>, <Op2>` | `add x0, x1, x2` | Addition (z. B. für Adressberechnung: `add x0, x0, msg@PAGEOFF`) |

**Hinweis:**
- `adrp` + `add` wird für **64-Bit-Adressen** verwendet:
  ```asm
  adrp x0, msg@PAGE    // Lade Seitenbasis (z. B. 0xFFFFFFFFF000)
  add x0, x0, msg@PAGEOFF // Addiere Offset (z. B. 0x123)
  ```

---

### **📌 Arithmetik/Logik**
| Befehl | Syntax | Beispiel | Beschreibung |
|--------|--------|----------|--------------|
| `add` | `add <Ziel>, <Op1>, <Op2>` | `add x0, x1, x2` | Addition |
| `sub` | `sub <Ziel>, <Op1>, <Op2>` | `sub x0, x1, x2` | Subtraktion |
| `and` | `and <Ziel>, <Op1>, <Op2>` | `and x0, x1, #0xFF` | Bitweises AND |
| `orr` | `orr <Ziel>, <Op1>, <Op2>` | `orr x0, x1, #0x100` | Bitweises OR |
| `eor` | `eor <Ziel>, <Op1>, <Op2>` | `eor x0, x1, x2` | Bitweises XOR |
| `lsl` | `lsl <Ziel>, <Op1>, <Shift>` | `lsl x0, x1, #2` | Logisches Shift Left |
| `lsr` | `lsr <Ziel>, <Op1>, <Shift>` | `lsr x0, x1, #2` | Logisches Shift Right |

---

### **📌 Sprünge und Funktionen**
| Befehl | Syntax | Beispiel | Beschreibung |
|--------|--------|----------|--------------|
| `b` | `b <Label>` | `b loop` | Unbedingter Sprung |
| `bl` | `bl <Label>` | `bl my_function` | Sprung mit Rücksprungadresse (`lr` = `x30`) |
| `ret` | `ret` | `ret` | Rücksprung (≡ `ret x30`) |
| `cbz` | `cbz <Reg>, <Label>` | `cbz x0, end` | Sprung, wenn Register **0** ist |
| `cbnz` | `cbnz <Reg>, <Label>` | `cbnz x0, loop` | Sprung, wenn Register **nicht 0** ist |
| `br` | `br <Reg>` | `br x1` | Sprung zu Adresse in Register |

**Hinweis:**
- `bl` speichert die Rücksprungadresse in `x30` (`lr`).
- `ret` lädt die Adresse aus `x30` in `pc`.

---

### **📌 Systemregister und Exception-Handling**
| Befehl | Syntax | Beispiel | Beschreibung |
|--------|--------|----------|--------------|
| `mrs` | `mrs <Reg>, <SysReg>` | `mrs x0, CurrentEL` | Lies Systemregister (z. B. aktueller Exception-Level) |
| `msr` | `msr <SysReg>, <Reg>` | `msr VBAR_EL1, x0` | Schreibe in Systemregister (z. B. Vector Base Address) |
| `svc` | `svc #<Imm>` | `svc #0x80` | Software-Interrupt (Systemaufruf) |
| `eret` | `eret` | `eret` | Rückkehr aus Exception |
| `dsb` | `dsb <Option>` | `dsb sy` | Data Synchronization Barrier (für Speicheroperationen) |
| `isb` | `isb` | `isb` | Instruction Synchronization Barrier |

**Wichtige Systemregister für Bootloader:**
| Register | Beschreibung | Beispiel |
|----------|--------------|----------|
| `CurrentEL` | Aktueller Exception-Level (0–3) | `mrs x0, CurrentEL` |
| `VBAR_EL1` | Vector Base Address für EL1 | `msr VBAR_EL1, x0` |
| `SCTLR_EL1` | System Control Register (MMU, Caches) | `mrs x0, SCTLR_EL1` |
| `SPSR_EL1` | Saved Program Status Register | `msr SPSR_EL1, x0` |
| `ELR_EL1` | Exception Link Register (Rücksprungadresse) | `msr ELR_EL1, x0` |
| `SP_EL0` | Stack-Pointer für EL0 | `msr SP_EL0, x0` |

---
## 🔹 **3. Bootloader-spezifische Aufgaben**

### **📌 Stack initialisieren**
```asm
// Stack-Pointer auf 2GB setzen (für QEMU virt)
ldr x0, =0x80000000
mov sp, x0
```

---
### **📌 Exception-Level prüfen und wechseln**
```asm
// Aktuellen Exception-Level auslesen
mrs x0, CurrentEL
cmp x0, #0x4         // EL1?
b.eq set_el1

// Falls nicht in EL1: Wechsel zu EL1
mov x0, #0x5         // EL1h (64-Bit)
msr SPSel, #1        // Nutze SP_EL1
msr ELR_EL1, lr      // Rücksprungadresse speichern
msr SPSR_EL1, xzr    // Statusregister zurücksetzen
eret                 // Rückkehr zu EL1

set_el1:
// Hier Code für EL1 ausführen
```

---
### **📌 Exception-Vector-Tabelle einrichten**
```asm
// Vector-Tabelle für EL1 (Alignment: 2KB)
.balign 0x800
vector_table:
    // Synchroner Exception (z. B. SVC)
    .balign 0x80
    b sync_exception

    // IRQ
    .balign 0x80
    b irq_handler

    // FIQ
    .balign 0x80
    b fiq_handler

    // Fehlerhandler
    .balign 0x80
    b error_handler

sync_exception:
irq_handler:
fiq_handler:
error_handler:
    b .  // Endlosschleife
```

---
### **📌 UART-Ausgabe (PL011 für QEMU/RPi)**
```asm
// UART-Basisadresse (QEMU virt: 0x9000000, RPi 3/4: 0x3F201000)
ldr x0, =0x9000000

// Nachricht ausgeben
adrp x1, msg@PAGE
add x1, x1, msg@PAGEOFF
mov x2, x1

loop:
    ldrb w3, [x2], #1    // Lade nächstes Zeichen
    cbz w3, done         // Ende, wenn Null-Terminator

    // Warte auf UART bereit (TXFE Bit)
uart_wait:
    ldr w4, [x0, #0x18]  // Flag-Register
    and w4, w4, #0x20    // Prüfe TXFE (Bit 5)
    cbz w4, uart_wait

    // Sende Zeichen
    str w3, [x0]         // Datenregister
    b loop

done:
    b .
```

---
### **📌 MMU aktivieren (Grundgerüst)**
```asm
// 1. Page-Tables einrichten (x0 = Basisadresse der Page-Tables)
adrp x0, page_tables@PAGE
add x0, x0, page_tables@PAGEOFF

// 2. MAIR_EL1 konfigurieren (Memory Attributes)
mov x1, #0xFF            // Normal Memory, Inner/Outer Write-Back
msr MAIR_EL1, x1

// 3. TCR_EL1 konfigurieren
mov x1, #0x100000        // TG0=0 (4KB Granularität), etc.
msr TCR_EL1, x1

// 4. TTBR0_EL1 setzen
msr TTBR0_EL1, x0

// 5. MMU aktivieren
mrs x1, SCTLR_EL1
orr x1, x1, #0x1        // Setze Bit 0 (M-Bit: MMU enable)
msr SCTLR_EL1, x1
dsb sy
isb
```

---
## 🔹 **4. Wichtige Adressen für QEMU und Raspberry Pi**

| Plattform | UART-Adresse | UART-Typ | Boot-Adresse | Exception-Level |
|-----------|--------------|----------|--------------|-----------------|
| QEMU `virt` | `0x9000000` | PL011 | `0x80000` | EL1 |
| Raspberry Pi 3/4 | `0x3F201000` | PL011 | `0x80000` | EL1 |
| Raspberry Pi 5 | `0x3F801000` | PL011 | `0x80000` | EL1 |

---
## 🔹 **5. Beispiel: Minimaler ARM64-Bootloader für QEMU**

```asm
/* boot.s - Minimaler ARM64-Bootloader für QEMU virt */

.section .text
.global _start

_start:
    /* 1. Stack initialisieren */
    ldr x0, =0x80000000
    mov sp, x0

    /* 2. Exception-Level prüfen (EL1?) */
    mrs x0, CurrentEL
    cmp x0, #0x4         // EL1?
    b.eq set_el1

    /* Falls nicht in EL1: Wechsel zu EL1 */
    mov x0, #0x5         // EL1h (64-Bit)
    msr SPSel, #1        // Nutze SP_EL1
    msr ELR_EL1, lr      // Rücksprungadresse speichern
    msr SPSR_EL1, xzr    // Statusregister zurücksetzen
    eret                 // Rückkehr zu EL1

set_el1:
    /* 3. Exception-Vector-Tabelle einrichten */
    ldr x0, =vector_table
    msr VBAR_EL1, x0

    /* 4. UART-Ausgabe: "Bootloader started!" */
    ldr x0, =0x9000000   // UART-Basisadresse (PL011)
    adrp x1, msg@PAGE
    add x1, x1, msg@PAGEOFF
    mov x2, x1
uart_loop:
    ldrb w3, [x2], #1    // Lade nächstes Zeichen
    cbz w3, uart_done    // Ende, wenn Null-Terminator

    /* Warte auf UART bereit */
uart_wait:
    ldr w4, [x0, #0x18]  // Flag-Register
    and w4, w4, #0x20    // Prüfe TXFE (Bit 5)
    cbz w4, uart_wait

    /* Sende Zeichen */
    str w3, [x0]         // Datenregister
    b uart_loop

uart_done:
    /* 5. C-Kernel aufrufen (später) */
    // bl kernel_main

    /* 6. Endlosschleife */
    b .

/* Exception-Vector-Tabelle */
.balign 0x800
vector_table:
    /* Synchroner Exception (z. B. SVC) */
    .balign 0x80
    b sync_exception

    /* IRQ */
    .balign 0x80
    b irq_handler

    /* FIQ */
    .balign 0x80
    b fiq_handler

    /* Fehlerhandler */
    .balign 0x80
    b error_handler

sync_exception:
irq_handler:
fiq_handler:
error_handler:
    b .

/* Daten */
.section .data
msg:
    .asciz "Bootloader started!\n"
```

---
---
## **📌 Checkliste: Was ein Bootloader können muss**
1. **Stack initialisieren** (`sp` setzen).
2. **Exception-Levels konfigurieren** (meist EL1 für Kernel).
3. **Exception-Vector-Tabelle einrichten** (`VBAR_EL1`).
4. **UART-Ausgabe für Debugging** (z. B. PL011 UART).
5. **Speicher initialisieren** (`.data` kopieren, `.bss` auf 0 setzen).
6. **C-Kernel aufrufen** (`bl kernel_main`).
7. **Endlosschleife** als Fallback (`b .`).

---
---
## **💡 Tipps für die Entwicklung**
- **QEMU-Debugging:**
  ```bash
  qemu-system-aarch64 -machine virt -kernel boot.bin -serial stdio -d int
  ```
  → Zeigt **Interrupts/Exceptions** an.

- **Disassemblieren:**
  ```bash
  aarch64-none-elf-objdump -d boot.elf
  ```
  → Zeigt den **Maschinencode** deines Assembler-Programms.

- **Symboltabelle anzeigen:**
  ```bash
  aarch64-none-elf-nm boot.elf
  ```
  → Listet alle **Symbole** (Labels, Funktionen) auf.

---
---
## **📚 Nützliche Ressourcen**
- [ARM64 Architecture Reference Manual](https://developer.arm.com/documentation/ddi0487/ca/)
- [QEMU ARM64 Documentation](https://www.qemu.org/docs/master/system/arm/aarch64.html)
- [Raspberry Pi 4 Bare-Metal Tutorial](https://github.com/bztsrc/raspi3-tutorial) (auch für ARM64 anpassbar)
- [ARM64 System Registers](https://developer.arm.com/documentation/ddi0595/2021-12/AArch64-Registers/AArch64-System-Registers)

---
---
### **🎯 Nächste Schritte für dich**
1. **Probiere den Beispiel-Bootloader in QEMU aus.**
2. **Erweitere ihn um:**
   - Eine **C-Funktion** (`kernel_main`), die vom Bootloader aufgerufen wird.
   - **Speicherinitialisierung** (`.data` und `.bss`).
   - **Exception-Handling** (z. B. für UART-Interrupts).
3. **Falls du Fragen hast:** Frag einfach! Ich helfe dir, den Code zu verstehen oder zu debuggen.

---
**Viel Erfolg beim Bootloader-Schreiben!** 🚀
Falls du etwas nicht verstehst oder ein konkretes Beispiel brauchst, lass es mich wissen.