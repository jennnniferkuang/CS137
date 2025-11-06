#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main (void) {
  char s1[] = "hi";
  char s2[] = "ho";
  if (*s1 == *s2) {
      printf("*s1 and *s2 are equal");
  } else {
      printf("*s1 and *s2 are not equal");
  }
}