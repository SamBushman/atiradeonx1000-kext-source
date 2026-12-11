uniform float fa[3];
void main() { float a = fa[3]; float b = fa[-1]; int k = 7; float c = fa[k]; float d[2]; d[2] = 1.0; gl_Position = vec4(a + b + c); }
