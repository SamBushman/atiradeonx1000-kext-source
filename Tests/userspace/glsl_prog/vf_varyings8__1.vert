varying vec4 v0, v1, v2, v3, v4, v5, v6, v7;
void main() { v0 = gl_Color; v1 = v0 + 1.0; v2 = v1 + 1.0; v3 = v2 + 1.0; v4 = v3 + 1.0; v5 = v4 + 1.0; v6 = v5 + 1.0; v7 = v6 + 1.0; gl_Position = ftransform(); }
