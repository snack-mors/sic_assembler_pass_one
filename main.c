
#include "headers.h"

int main(int argc, char *argv[]) {


    FILE* fptr;

    Symtable table = NULL;
    if (argc != 2) {
        printf("ERROR: USAGE is %s <filename>\n", argv[0]);
        return -1;
    }
    fptr = fopen(argv[1], "r");
    if (fptr == NULL) {
        printf("The file could not be opened");
        return -1;
    }

    // pass the address of the head; fileHandler can both mutate it AND return status
    if (fileHandler(fptr, &table) != 0) {
        DestroySymbolTable(table);
        fclose(fptr);
        return -1;
    }
    PrintSymbols(table);
    DestroySymbolTable(table);
    fclose(fptr);
    return 0;
}