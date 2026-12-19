#version 120
void main(){ mat2 a = mat2(1.0,2.0,3.0,4.0); mat2 t = transpose(a); gl_FragColor = vec4(t[0], t[1]) / 4.0; }
