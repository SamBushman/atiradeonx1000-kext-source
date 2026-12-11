attribute vec3 pos; attribute vec2 st; attribute float w0; attribute mat3 rot; varying vec2 uv; varying float k;
void main() { uv = st; k = w0; gl_Position = vec4(rot * pos, 1.0); }
