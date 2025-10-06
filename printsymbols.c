//
// Created by Shado on 10/3/2025.
//

#include "headers.h"

void PrintSymbols(Symtable table) {
  if (table == NULL) return;                // base case
  PrintSymbols(table->next);                // recurse first
  printf("%-8s\t%04X\n", table->name, table->address);
}
