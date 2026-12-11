uniform float u[]; varying float v[]; void main() { float a = u[10]; v[3] = a; gl_Position = vec4(u[2] + float(u.length())); }
