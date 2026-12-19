uniform sampler2D tex; uniform vec4 u;
void main(){ vec4 c = texture2D(tex, gl_TexCoord[0].st); if (c.b > 0.1 && gl_FragCoord.x < 16.0) discard; gl_FragColor = vec4(1.0, 0.0, 0.0, 1.0); }
