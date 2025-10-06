//
// Created by Shado on 10/3/2025.
//

#ifndef HEADERS_H
#define HEADERS_H

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct symbol_linked_list {
    char name[7];
    int address;
    int sourceLine;
    struct symbol_linked_list *next;
};

typedef struct symbol_linked_list Symbol;
typedef struct symbol_linked_list *Symtable;

typedef struct {
    Symtable table;
    int size;
} SymbolHashTable;

static const char *OPTAB[] = {
    "ADD", "AND","COMP", "DIV", "J", "JEQ", "JGT", "JLT", "JSUB",
    "LDA", "LDCH", "LDL", "LDX", "MUL", "OR", "RD", "RSUB", "STA",
    "STCH", "STL", "STX", "SUB", "TD", "TIX", "WD", NULL };

static const char *DIRTAB[] = {
    "START","END","WORD","BYTE","RESW","RESB", NULL
};

void DestroySymbolTable(Symtable table);
int SymbolExists(Symtable table, char name[7]);
void PrintSymbols(Symtable table);
Symtable InsertSymbol(Symtable table, char name[7], int address, int srcline);
int fileHandler(FILE *fp, Symtable *ptable);
int InOptab(const char *word);
int InDirtab(const char *word);

#endif //HEADERS_H
