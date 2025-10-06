//
// Created by Shado on 10/3/2025.
//
#include "headers.h"

void DestroySymbolTable(Symtable table){
  Symbol *current = table;
  Symbol *nextNode;

  while(current != NULL){
    nextNode = current->next;
    free(current);
    current = nextNode;
  }

  current = NULL;
 }