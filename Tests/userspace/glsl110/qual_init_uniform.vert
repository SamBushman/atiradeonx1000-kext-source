uniform float u = 1.0; varying float v = 2.0; attribute float a = 3.0;
void main() { gl_Position = vec4(u + v + a); }
