varying vec3 n;
vec3 xf(vec3 v) { return v * 2.0; }
void side(out float o, in float i) { o = i * i; }
void main() { float t; side(t, gl_Vertex.x); n = xf(gl_Normal) * t; gl_Position = ftransform(); }
