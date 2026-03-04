#include <stdio.h>
#include <stdlib.h>

int TOH(int s, int d, int temp, int n) {

  if (n == 0)
    return 0;
  TOH(s, temp, d, n - 1);
  printf("%d -> %d\n", s, d);
  TOH(temp, d, s, n - 1);

  return 0;
}

int main() {

  int n;
  scanf("%d", &n);
  TOH(1, 2, 3, n);

  return 0;
  }
