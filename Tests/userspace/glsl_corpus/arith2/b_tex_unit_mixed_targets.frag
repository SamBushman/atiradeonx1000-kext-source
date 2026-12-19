uniform sampler2D a; uniform sampler1D b; uniform vec4 u;
void main(){ gl_FragColor = texture2D(a, u.xy)*0.5 + texture1D(b, u.y)*0.5; }
