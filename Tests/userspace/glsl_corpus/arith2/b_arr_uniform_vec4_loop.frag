uniform vec4 uv4[4];
void main(){ vec4 s = vec4(0.0); for (int i = 0; i < 4; i++) s += uv4[i]; gl_FragColor = s*0.25; }
