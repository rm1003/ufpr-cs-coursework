#include <bits/stdc++.h>

using ll = long long;

int gcd (int a, int b) {
	return b==0 ? a : gcd(b,a%b);
}

int lcm (int a, int b) {
	return a/gcd(a,b)*b;
}

void troca(int v[], int a, int b) {
	int x;
	x = v[a];
	v[a] = v[b];
	v[b] = x;
}

void solve (int v[], int a, int b) {
	if (a > b)
		return;
	troca(v, a, b);
	return solve(v, a + 1, b - 1);
}

int main () {
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);

	int t = 1;
	int a, b;
	int v[100];
	std::cin >> a >> b;
	for (int i = 1; i <= b; i++) {
		std::cin >> v[i];
	}

	while (t--) {
		solve(v, a, b);
		for (int i = 1; i <= b; i++) {
			std::cout << v[i] << ' ' ;
		}
		std::cout << '\n';
	}

	return 0;
}

