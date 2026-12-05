#include <stdlib.h>
#include <stdio.h>

int expon(int x, int n) {
	if (n == 0)
		return 1;
	return x * expon(x, n - 1);
}

int pol(int p[], int a, int b, int x) {
	if (a > b)
		return 0;
	else if (a == b)
		return p[b] * expon(x, b - a);
	return (p[b] * expon(x, b - a)) + pol(p, a, b - 1, x);
}

int main() {
	int v[100];
	int a = 0;
	int b, x;
	scanf("%d %d", &b, &x);
	for (int i = 0; i < b; i++) {
		scanf("%d", &v[i]);
	}
	printf("%d", pol(v, a, b, x));
	return 0;
}

