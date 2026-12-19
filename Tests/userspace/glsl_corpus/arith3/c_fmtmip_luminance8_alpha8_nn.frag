uniform sampler2D tex; uniform vec4 u;
void main(){ gl_FragColor = texture2D(tex, gl_TexCoord[0].st, u.x); }
