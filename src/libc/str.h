#ifndef STR_H
#define STR_H

#include <stddef.h>

size_t kstrlen(const char *str);
void kreverse(char str[], int length);
void kitoa(int num, char *str, int base);

#endif
