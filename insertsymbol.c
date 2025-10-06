//
// Created by Shado on 10/3/2025.
//
#include "headers.h"

Symtable InsertSymbol(Symtable table, char name[7], int addr, int srcline){

      Symbol* new;

      new = calloc(1, sizeof(Symbol));
      strcpy(new->name, name);
      new->address = addr;
      new->sourceLine = srcline;
      new->next = table;
      table = new;

      return table;
  }