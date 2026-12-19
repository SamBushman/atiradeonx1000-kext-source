uniform mat4 m;
void main(){ vec4 s = vec4(0.0); for (int i = 0; i < 4; i++) s += m[i]; gl_FragColor = s * 0.25; }
