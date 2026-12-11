float helper(float x);
void main() { gl_Position = vec4(helper(gl_Vertex.x), 0.0, 0.0, 1.0); }
