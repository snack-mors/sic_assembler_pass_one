//
// Created by Shado on 10/4/2025.
//
#include "headers.h"

int fileHandler(FILE *fp, Symtable *ptable) {
    char line[1024];
    char *tokenList[3] = {NULL, NULL, NULL};
    char *token;
    int tokenCount = 0;
    const char *search = " \t\n\r";
    int sourceLine = 0;
    int locationCounter = 0;     // LOCCTR
    const int word = 3;          // SIC word size, kept getting confused about magic numbers.
    int startSeen = 0;
    int endSeen = 0;
    int startAddr = 0;

    while (fgets(line, sizeof(line), fp) != NULL) {
        sourceLine++;

        // reset tokens per line
        tokenCount = 0;
        tokenList[0] = tokenList[1] = tokenList[2] = NULL;

        // skip pure comment lines (leading whitespace allowed), error on blank
        char *p = line;
        while (*p == ' ' || *p == '\t') p++;
        if (*p == '#') continue;
        if (*p == '\0' || *p == '\n') {
            printf("ERROR: BLANK LINES ARE NOT ALLOWED!\n");
            return -1;
        }

        // tokenize up to 3 tokens
        token = strtok(line, search);
        while (token && tokenCount < 3) {
            tokenList[tokenCount++] = token;
            token = strtok(NULL, search);
        }

        // 3 tokens: LABEL MNEMONIC OPERAND
        if (tokenCount == 3) {
            const char *lbl = tokenList[0];
            const char *mn  = tokenList[1];
            const char *op  = tokenList[2];

            if (InDirtab(mn)) {
                // START
                if (strcmp(mn, "START") == 0) {
                    if (!op || startSeen) { printf("ERROR: BAD START AT LINE %d\n", sourceLine); return -1; }
                    int addr = (int)strtol(op, NULL, 16);
                    locationCounter = addr;             // set before inserting label
                    startSeen = 1; startAddr = addr;

                    if (SymbolExists(*ptable, lbl)) return -1;
                    *ptable = InsertSymbol(*ptable, lbl, locationCounter, sourceLine);
                }
                // END
                else if (strcmp(mn, "END") == 0) {
                    // label on END line allowed per your spec
                    if (lbl) {
                        if (SymbolExists(*ptable, lbl)) return -1;
                        *ptable = InsertSymbol(*ptable, lbl, locationCounter, sourceLine);
                    }
                    endSeen = 1;

                    if (op && !SymbolExists(*ptable, op)) *ptable = InsertSymbol(*ptable, op, -1, sourceLine);
                    // no LOCCTR advance
                }
                // Other directives with operand
                else {
                    if (SymbolExists(*ptable, lbl)) return -1;
                    *ptable = InsertSymbol(*ptable, lbl, locationCounter, sourceLine);

                    if (strcmp(mn, "WORD") == 0) {
                        if (!op) return -1;
                        locationCounter += word;

                    } else if (strcmp(mn, "RESW") == 0) {
                        if (!op) return -1;
                        int n = (int)strtol(op, NULL, 10);
                        locationCounter += word * n;

                    } else if (strcmp(mn, "RESB") == 0) {
                        if (!op) return -1;
                        int n = (int)strtol(op, NULL, 10);
                        locationCounter += n;

                    } else if (strcmp(mn, "BYTE") == 0) {
                        if (!op) return -1;
                        const char *s = op;
                        if ( ((s[0]=='C') || (s[0]=='X')) && s[1]=='\'' ) {
                            const char *q = strchr(s+2, '\'');
                            if (!q) return -1;                     // malformed
                            int len = (int)(q - (s+2));
                            if (s[0]=='C') locationCounter += len;  // chars
                            else {                                   // hex
                                if (len % 2) return -1;              // odd hex count
                                locationCounter += len/2;
                            }

                        } else {
                            return -1; // malformed BYTE
                        }

                    } else {
                        return -1; // defensive: unknown directive
                    }
                }
            }
            else if (InOptab(mn)) {
                // LABEL OPCODE OPERAND
                if (SymbolExists(*ptable, lbl)) return -1;
                *ptable = InsertSymbol(*ptable, lbl, locationCounter, sourceLine);
                locationCounter += 3; // SIC opcode size
            }
            else {
                // bad mnemonic
                printf("ASSEMBLY ERROR:\nLine %d Unknown mnemonic %s\n", sourceLine, mn);
                return -1;
            }
        }

        // 2 tokens: either LABEL MNEMONIC OR MNEMONIC OPERAND
        else if (tokenCount == 2) {
            const char *t0 = tokenList[0];
            const char *t1 = tokenList[1];

            int secondIsMnemonic = (InOptab(t1) || InDirtab(t1));
            if (secondIsMnemonic) {
                // LABEL MNEMONIC (no operand)
                if (InOptab(t1)) {
                    // allow zero-operand opcodes. Others still +3 in SIC.
                    if (SymbolExists(*ptable, t0)) return -1;
                    *ptable = InsertSymbol(*ptable, t0, locationCounter, sourceLine);
                    locationCounter += 3;
                } else {
                    // directive without operand: END is OK, others need operand
                    if (strcmp(t1, "END") == 0) {
                        if (SymbolExists(*ptable, t0)) return -1;
                        *ptable = InsertSymbol(*ptable, t0, locationCounter, sourceLine);
                        endSeen = 1; // no LOCCTR advance
                    } else {
                        printf("ASSEMBLY ERROR:\nLine %d %s requires an operand\n", sourceLine, t1);
                        return -1;
                    }
                }
            } else {
                // MNEMONIC OPERAND (no label)
                if (InOptab(t0)) {
                    locationCounter += 3;
                } else if (InDirtab(t0)) {
                    // handle directives with operand
                    if (strcmp(t0, "START") == 0) {
                        if (startSeen) { printf("ERROR: BAD START AT LINE %d\n", sourceLine); return -1; }
                        int addr = (int)strtol(t1, NULL, 16);
                        locationCounter = addr; startSeen = 1; startAddr = addr;
                    } else if (strcmp(t0, "WORD") == 0) {
                        locationCounter += word;
                    } else if (strcmp(t0, "RESW") == 0) {
                        int n = (int)strtol(t1, NULL, 10);
                        locationCounter += word * n;
                    } else if (strcmp(t0, "RESB") == 0) {
                        int n = (int)strtol(t1, NULL, 10);
                        locationCounter += n;
                    } else if (strcmp(t0, "BYTE") == 0) {
                        const char *s = t1;
                        if ( ((s[0]=='C') || (s[0]=='X')) && s[1]=='\'' ) {
                            const char *q = strchr(s+2, '\'');
                            if (!q) return -1;
                            int len = (int)(q - (s+2));
                            if (s[0]=='C') locationCounter += len;
                            else { if (len % 2) return -1; locationCounter += len/2; }
                        } else {
                            return -1;
                        }
                    } else if (strcmp(t0, "END") == 0) {
                        endSeen = 1; // operand allowed
                        //
                    } else {
                        return -1;
                    }
                } else {
                    printf("ASSEMBLY ERROR:\nLine %d Unknown mnemonic %s\n", sourceLine, t0);
                    return -1;
                }
            }
        }

        // --- 1 token: MNEMONIC only ---
        else if (tokenCount == 1) {
            const char *mn = tokenList[0];
            if (InOptab(mn)) {
                // RSUB fits; other opcodes still +3 in SIC (operand resolved in Pass 2)
                locationCounter += 3;
            } else if (InDirtab(mn)) {
                if (strcmp(mn, "END") == 0) {
                    endSeen = 1; // no LOCCTR advance
                } else {
                    printf("ASSEMBLY ERROR:\nLine %d %s requires an operand\n", sourceLine, mn);
                    return -1;
                }
            } else {
                printf("ASSEMBLY ERROR:\nLine %d Unknown mnemonic %s\n", sourceLine, mn);
                return -1;
            }
        }
        // tokenCount == 0 should not happen due to blank check above
    }

    //
    if (!startSeen) {
      printf("ASSEMBLY ERROR: START NOT SEEN\n");
      return -1;
    }
    else if (!endSeen) {
      printf("ASSEMBLY ERROR: END NOT SEEN\n");
      return -1;
    }

    return 0;
}
