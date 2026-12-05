#include <stdlib.h>
#include <stdio.h>

int soma(int v[], int a, int b) {
	if (a > b)
		return b;
	return v[b] + soma(v, a, b - 1);
}

int main() {
	int a, b;
	int v[100];
	a = 1;
	scanf("%d", &b);
	for (int i = 1; i <= b; i++) {
		scanf("%d", &v[i]);
	}
	printf("%d\n", soma(v, a, b));
	return 0;
}

