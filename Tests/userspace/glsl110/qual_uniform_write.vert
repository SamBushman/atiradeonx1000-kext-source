uniform float u; attribute vec4 a; varying vec4 v;
void main() { u = 1.0; a = vec4(0.0); v = a; gl_Vertex = a; gl_Position = v; }
