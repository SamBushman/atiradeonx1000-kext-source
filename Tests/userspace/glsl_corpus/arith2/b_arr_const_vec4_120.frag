#version 120

void main(){ const vec4 c[2] = vec4[2](vec4(0.1, 0.2, 0.3, 0.4), vec4(0.4, 0.3, 0.2, 0.1)); vec4 s = vec4(0.0); for (int i = 0; i < 2; i++) s += c[i]; gl_FragColor = s*0.5; }
