# SIC Assembler — Pass 1 (C)

This is **Pass 1** of a SIC assembler. It reads a SIC assembly source file, validates basic syntax/directives, builds a **symbol table** with addresses, and prints it. Pass 2 (object code emission) is out of scope for this project.


> This repo provides a simple Makefile that builds an executable named `project1`.

---

## Build

```bash
make
```

This produces `./project1`.

To clean:
```bash
make clean
```

> Requirements: a C compiler (e.g., `gcc`) and POSIX `make`.

---

## Run

```bash
./project1 samples/copy.sic
```

`project1` prints the symbol table in **source order** (labels and their addresses in hex).

Example (snippet):

```
COPY     1000
FIRST    1000
CLOOP    1003
ENDFIL   1015
...
```

---

## Project layout

```
.
├── main.c
├── fileHandler.c
├── insertsymbol.c
├── printsymbols.c
├── brenhelper.c
├── symbolexists.c
├── destroysymboltable.c
├── headers.h
├── Makefile
└── samples/
    └── copy.sic
```

- `headers.h` – shared types & prototypes (e.g., `Symbol`, `Symtable`, `fileHandler`, helpers).
- `fileHandler.c` – **Pass 1** parser: tokenizes lines, handles opcodes/directives, maintains `LOCCTR`, inserts labels into the symbol table, and reports errors.
- `insertsymbol.c`, `symbolexists.c`, `printsymbols.c`, `destroysymboltable.c` – symbol table primitives.
- `main.c` – sets up the file, calls `fileHandler`, prints the table, frees memory.

---

## Input format (SIC quick refresher)

A line is:
```
[label]   mnemonic   [operand]
```

- **Opcodes** (SIC) are always 3 bytes (e.g., `LDA`, `STA`, `JSUB`, `RSUB`, …).
- **Directives**: `START`, `END`, `WORD`, `BYTE`, `RESW`, `RESB`.  
  - `START addr` sets the initial address (hex).  
  - `END [label]` ends pass 1 (operand optional; no LOCCTR change).  
  - `WORD` adds 3 bytes.  
  - `RESW n` reserves `3 * n` bytes.  
  - `RESB n` reserves `n` bytes.  
  - `BYTE C'...'` reserves number of characters; `BYTE X'...'` reserves hexDigits/2 (must be even).

---

## Error behavior (per spec)
On a fatal assembly error, the program stops and prints:

```
ASSEMBLY ERROR:
<the full source line>
Line <n> <description of error>
```

Examples: duplicate symbol, unknown mnemonic, malformed `BYTE` (odd hex), missing operands, duplicate `START`, blank line, etc.

---

## Sample program

`samples/copy.sic` (aligned, standard SIC style):

```
COPY      START   1000
FIRST     STL     RETADR
CLOOP     JSUB    RDREC
          LDA     LENGTH
          COMP    ZERO
          JEQ     ENDFIL
          JSUB    WRREC
          J       CLOOP
ENDFIL    LDA     EOF
          STA     BUFFER
          LDA     THREE
          STA     LENGTH
          JSUB    WRREC
          LDL     RETADR
          RSUB
EOF       BYTE    C'EOF'
THREE     WORD    3
ZERO      WORD    0
RETADR    RESW    1
LENGTH    RESW    1
BUFFER    RESB    4096
RDREC     LDX     ZERO
          LDA     ZERO
RLOOP     TD      INPUT
          JEQ     RLOOP
          RD      INPUT
          COMP    ZERO
          JEQ     EXIT
          STCH    BUFFER,X
          TIX     MAXLEN
          JLT     RLOOP
EXIT      STX     LENGTH
          RSUB
INPUT     BYTE    X'F1'
MAXLEN    WORD    4096
WRREC     LDX     ZERO
WLOOP     TD      OUTPUT
          JEQ     WLOOP
          LDCH    BUFFER,X
          WD      OUTPUT
          TIX     LENGTH
          JLT     WLOOP
          RSUB
OUTPUT    BYTE    X'05'
          END     FIRST
```

---

## Notes
- The symbol table is printed in **source order** (using a recursive print) for readability; the spec’s example shows ascending address, but source order is acceptable unless otherwise required.
- `fileHandler` updates the symbol table head by pointer (e.g., `fileHandler(f, &table)`), returns `0` on success, `-1` on error.

