uniform vec4 tint; uniform mat4 m; varying vec4 v;
void main() { v = tint * gl_Color; gl_Position = m * gl_Vertex; }
