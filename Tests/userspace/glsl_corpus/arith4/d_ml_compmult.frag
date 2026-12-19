uniform mat2 m;
void main(){ mat2 a = m; for (int i = 0; i < 3; i++) a = matrixCompMult(a, m); gl_FragColor = vec4(a[0], a[1]); }
