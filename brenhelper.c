//
// Created by Shado on 10/4/2025.
//
#include "headers.h"

int InOptab(const char *word) {
    for (int i = 0; OPTAB[i]; i++) {
        if (strcmp(word, OPTAB[i]) == 0) return 1;
    }
    return 0;
}

int InDirtab(const char *word) {
    for (int i = 0; DIRTAB[i]; i++) {
        if (strcmp(word, DIRTAB[i]) == 0) return 1;
    }
    return 0;
}
