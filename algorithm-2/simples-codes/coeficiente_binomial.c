#include <stdlib.h>
#include <stdio.h>

int fatorial (int n) {
	if (n == 0 || n == 1)
		return 1;
	return n * fatorial(n - 1);
}

int cb(int n, int k) {
	if (k == 0 | k == n)
		return 1;
	return fatorial(n)/(fatorial(k) * fatorial(n - k));
}

int main() {
	int n, k;
	scanf("%d %d", &n, &k);
	printf("%d\n", cb(n, k));
	return 0;
}

