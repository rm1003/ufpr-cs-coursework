#include <stdlib.h>
#include <stdio.h>

int exponencial(int x, int n) {
	if (n == 0)
		return 1;

	if (n % 2 == 0) {
		int m = exponencial(x, n / 2);
		return m * m;
	} else {
		int m = exponencial(x, n / 2);
		return x * m * m;
	}
}

int main() {
	int x, n;
	scanf("%d %d", &x, &n);
	printf("%d\n", exponencial(x,n));
	return 0;
}

