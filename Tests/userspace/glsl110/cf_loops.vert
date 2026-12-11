uniform int n;
void main() {
  float s = 0.0;
  for (int i = 0; i < 4; i++) { if (i == 2) continue; if (i == 3) break; s += float(i); }
  int j = 0; while (j < 3) { j++; s += 1.0; if (s > 100.0) break; }
  int k = 0; do { k++; s *= 2.0; } while (k < 2);
  for (;;) { s += 1.0; break; }
  for (int a = 0, b = 5; a < b; a += 2) s += float(a);
  gl_Position = vec4(s);
}
