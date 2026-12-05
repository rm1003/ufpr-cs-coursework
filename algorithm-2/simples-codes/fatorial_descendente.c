#include <stdlib.h>
#include <stdio.h>

int fatD(int n, int k) {
	if (k == 1)
		return n;
	return n * fatD(n - 1, k - 1);
}	

int main() {
	int n, k;
	scanf("%d %d", &n, &k);
	printf("%d\n", fatD(n, k));
	return 0;
}

