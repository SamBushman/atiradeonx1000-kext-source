uniform samplerCube c; uniform sampler2D t; uniform vec4 u;
void main(){ gl_FragColor = textureCube(c, u.xyz)*0.5 + texture2D(t, vec2(u.w))*0.5; }
