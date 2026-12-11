float a[]; float b[0]; float c[-1]; float d[2.0]; float e[2][2]; float f[3] = float[3](1.0, 2.0, 3.0); float g[2] = float[2](1.0); const int N = 3; float h[N]; uniform int n; float i[n];
void main() { float x = a[0]; gl_Position = vec4(x); }
