uniform sampler2D tex; uniform vec4 u;
void main(){ vec4 t = texture2D(tex, vec2(0.375, 0.125)); gl_FragColor = t*u.x + vec4(u.y); }
