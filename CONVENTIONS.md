# C / C++ Conventions

> Gültig für: `.c`, `.h`, `.cpp`, `.hpp`

---

## 1. Datei-Header

```c
/**
 * @file   cpu_sim.c
 * @brief  Simuliert einen einfachen 8-Bit-Prozessor (Fetch-Decode-Execute).
 *
 * @details
 *   Implementiert Registersatz, ALU-Operationen und einen minimalen
 *   Instruction-Set (16 Opcodes). Kein Pipelining.
 *
 * @author  Lukas
 * @version 0.3.1
 */
```

---

## 2. Funktionen

### Header-Datei (Deklaration)

```c
/**
 * @brief  Führt einen Fetch-Decode-Execute-Zyklus aus.
 *
 * @param[in,out] cpu   Zeiger auf den CPU-Zustand (wird modifiziert)
 * @param[in]     mem   Schreibgeschützter Speicher
 * @return             0 bei Erfolg, negativer Fehlercode bei HALT/Fehler
 *
 * @note   Ruft intern decode() und execute() auf; nicht thread-safe.
 */
int cpu_step(CpuState *cpu, const uint8_t *mem);
```

### Quelle (Definition)

```c
int cpu_step(CpuState *cpu, const uint8_t *mem) {
    /* Nächsten Opcode aus Speicher laden */
    uint8_t opcode = mem[cpu->pc++];

    /* Dekodieren und ausführen – gibt 0 zurück wenn HALT erreicht */
    return execute(cpu, opcode, mem);
}
```

**Regeln:**
- Doxygen-Kommentare nur in Header-Dateien (Schnittstelle)
- In `.c`/`.cpp`-Dateien: Block-Kommentare für Sektionen, Inline für Nicht-Offensichtliches
- Kein Kommentar-Spam für selbsterklärendes Code

---

## 3. Structs & Typen

```c
/**
 * @brief Vollständiger Zustand des simulierten Prozessors.
 *
 * Alle Register sind 8-Bit breit. Der Stack wächst nach unten.
 */
typedef struct {
    uint8_t  reg[8];   /**< Allgemeine Register R0–R7               */
    uint16_t pc;       /**< Program Counter                          */
    uint8_t  sp;       /**< Stack Pointer (zeigt auf nächsten freien Platz) */
    uint8_t  flags;    /**< Status-Flags: Bit 0=Zero, Bit 1=Carry    */
} CpuState;
```

---

## 4. Makros & Konstanten

```c
/** Größe des simulierten RAM in Bytes (64 KiB). */
#define MEM_SIZE    (64 * 1024)

/** Gibt 1 zurück wenn das Zero-Flag in `flags` gesetzt ist. */
#define FLAG_ZERO(f)   (((f) >> 0) & 1)
```

- Makros mit Parametern immer in Klammern schützen
- Präferenz für `constexpr` / `const` in C++ statt `#define` für Werte

---

## 5. C++-spezifisch

```cpp
/**
 * @brief Verwaltet den Simulationszustand und steuert den Ablauf.
 *
 * @note Nicht kopierbar (Rule of Three/Five beachten).
 */
class Simulator {
public:
    explicit Simulator(size_t mem_size);
    ~Simulator();

    /** Führt `n` Zyklen aus. Gibt false zurück wenn HALT erreicht. */
    bool run(unsigned int n);

private:
    CpuState  _cpu;       ///< Aktueller CPU-Zustand
    uint8_t  *_mem;       ///< Heap-allozierter Speicher
};
```

---

## 6. Benennungskonventionen

| Typ               | Stil            | Beispiel     |
|-------------------|-----------------|--------------|
| Variable/Funktion | snake_case      | `cpu_step`   |
| Makro/Konstante   | SCREAMING_SNAKE | `MEM_SIZE`   |
| Struct/Typedef    | PascalCase      | `CpuState`   |
| C++ Klasse        | PascalCase      | `Simulator`  |
| Private Member    | _snake_case     | `_mem`       |
| Header Guard      | FILE_H          | `CPU_SIM_H`  |

---

## 7. TODOs

```c
/* TODO(lukas): Pipelining-Stufen hinzufügen (nach Basis-ISA abgeschlossen) */
/* FIXME: Overflow bei pc++ wenn pc == 0xFFFF nicht geprüft */
/* HACK: Temporärer Cast um MSVC-Warnung zu unterdrücken – sauber lösen */
```