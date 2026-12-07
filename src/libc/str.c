#include <stdbool.h>
#include <stddef.h>

size_t kstrlen(const char *str) {
  size_t len = 0;
  while (str[len])
    len++;
  return len;
}

void kreverse(char str[], int length) {
  int start = 0;
  int end = length - 1;
  while (start < end) {
    char temp = str[start];
    str[start] = str[end];
    str[end] = temp;
    end--;
    start++;
  }
}

void kitoa(int num, char *str, int base) {
  int i = 0;
  bool isNegative = false;

  if (num == 0) {
    str[i++] = '0';
    str[i] = '\0';
    return;
  }

  if (num < 0 && base == 10) {
    isNegative = true;
    num = -num;
  }

  while (num != 0) {
    int rem = num % base;
    str[i++] = (rem > 9) ? (rem - 10) + 'a' : rem + '0';
    num = num / base;
  }

  if (isNegative)
    str[i++] = '-';

  str[i] = '\0';

  kreverse(str, i);
}
