uniform vec3 v[4];
void main(){ vec3 s = vec3(0.0); for (int i = 0; i < 4; i++) s += v[i]; gl_FragColor = vec4(s*0.25, 1.0); }
