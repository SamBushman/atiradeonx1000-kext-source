#version 120
void main(){ mat2 a = mat2(vec2(1.0,0.0), vec2(0.0,2.0)); vec2 r = a * vec2(0.5, 0.25); gl_FragColor = vec4(r, 0.0, 1.0); }
