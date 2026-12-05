#include <stdlib.h>
#include <stdio.h>

int pal(int v[], int a, int b) {
	if (a >= b)
		return 1;
	if (v[a] == v[b])
		return pal(v, a + 1, b - 1);
	return 0;
}

int main() {
	int a, b, v[100];
	scanf("%d %d", &a, &b);
	for (int i = 1; i <= b; i++) {
		scanf("%d", &v[i]);
	}
	if(pal(v, a, b)){
		printf("Yes\n");
	} else {
		printf("No\n");
	}
	return 0;
}

