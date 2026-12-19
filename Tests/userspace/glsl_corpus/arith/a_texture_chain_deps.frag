uniform sampler2D tex; uniform vec4 u;
void main(){ vec2 p = u.xy; for (int i = 0; i < 4; i++) p = texture2D(tex, p).xy; gl_FragColor = vec4(p, 0.0, 1.0); }
