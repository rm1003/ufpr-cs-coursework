#include <stdlib.h>
#include <stdio.h>

int exponencial(int x, int n) {
	if (n == 0)
		return 1;
	return x * exponencial(x, n - 1);
}

int main() {
	long long x, n;
	scanf("%lld %lld", &x, &n);
	printf("%d\n", exponencial(x,n));
	return 0;
}

