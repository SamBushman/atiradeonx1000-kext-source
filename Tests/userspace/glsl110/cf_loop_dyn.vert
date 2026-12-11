uniform int n;
void main() { float s = 0.0; for (int i = 0; i < n; i++) s += 1.0; int k = n; while (k > 0) { k--; s += 2.0; } gl_Position = vec4(s); }
