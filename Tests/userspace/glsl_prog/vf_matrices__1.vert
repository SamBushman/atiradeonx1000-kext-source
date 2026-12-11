uniform mat4 mv; uniform mat3 nm; uniform mat2 m2; varying vec3 n;
void main() { n = nm * gl_Normal; gl_Position = mv * gl_Vertex + vec4(m2 * gl_Vertex.xy, 0.0, 0.0); }
