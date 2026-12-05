#include <stdlib.h>
#include <stdio.h>

int pfvo(int v[], int a, int b) {
	if (a > b)
		return a - 1;
	int m = (a+b) / 2;
	if (m == v[m])
		return m;
	else if (m < v[m])
		return pfvo(v, m + 1, b);
	return pfvo(v, a, m);
}

int main() {
	int a, b;
	int v[100];
	scanf("%d %d", &a, &b);
	for (int i = 1; i <= b; i++)
		scanf("%d", &v[i]);
	printf("%d\n", pfvo(v, a, b));
	return 0;
}

