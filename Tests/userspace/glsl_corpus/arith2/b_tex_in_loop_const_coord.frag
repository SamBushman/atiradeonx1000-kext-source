uniform sampler2D tex; uniform vec4 u;
void main(){ vec4 s = vec4(0.0); for (int i = 0; i < 4; i++) s += texture2D(tex, vec2(0.625, 0.375))*u.x; gl_FragColor = s*0.5; }
