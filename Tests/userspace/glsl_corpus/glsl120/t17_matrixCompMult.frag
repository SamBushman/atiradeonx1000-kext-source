#version 120
void main(){ mat2 a = mat2(1.0,2.0,3.0,4.0); mat2 b = mat2(0.5,0.25,0.125,0.0625); mat2 c = matrixCompMult(a, b); gl_FragColor = vec4(c[0], c[1]); }
