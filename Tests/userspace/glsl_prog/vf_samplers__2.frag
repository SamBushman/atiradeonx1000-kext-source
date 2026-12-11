varying vec2 uv; uniform sampler2D a; uniform sampler2D b; uniform samplerCube c; uniform sampler3D d; uniform sampler2DShadow e;
void main() { gl_FragColor = texture2D(a, uv) + texture2D(b, uv) + textureCube(c, vec3(uv, 0.0)) + texture3D(d, vec3(uv, 0.0)) + shadow2D(e, vec3(uv, 0.0)); }
