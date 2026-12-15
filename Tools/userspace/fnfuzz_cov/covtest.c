int cov_a(int x) { if (x == 0x5a5a1234) return 7; if (x < 0) return -1; return x + 1; }
int cov_b(int *p, int n) { int i; int s = 0; for (i = 0; i < n && i < 4; i++) { p[i] = i; s += i; } if (s == 12345) { p[0] = 99; return 5; } return s; }
