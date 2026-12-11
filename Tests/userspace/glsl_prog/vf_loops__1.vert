varying float acc; uniform float n[4];
float sum(float a, float b, float c) { return a + b + c; }
void main() { float s = 0.0; for (int i = 0; i < 4; i++) { s += n[i] * sum(s, 1.0, float(i)); } acc = s; gl_Position = ftransform(); }
