//
// Created by Shado on 10/3/2025.
//
#include "headers.h"

int SymbolExists(Symtable table, char name[7]){
  Symbol *symbol = table;
  while(symbol != NULL){
    if(strncmp(symbol->name, name, sizeof(symbol->name)) == 0){
      return 1;
    }
    symbol = symbol->next;
  }

  return 0;
  }