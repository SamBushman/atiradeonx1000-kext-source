vec4 a1(vec4 v); vec4 a2(vec4 v); uniform vec4 off;
void main() { gl_Position = a2(a1(gl_Vertex)) + off; }
