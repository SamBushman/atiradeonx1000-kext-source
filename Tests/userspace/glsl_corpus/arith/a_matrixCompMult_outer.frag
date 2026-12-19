uniform vec4 u; uniform vec4 w;
void main(){ mat2 a = mat2(u.x, u.y, u.y, u.x); mat2 b = mat2(w.x, w.y, w.y, w.x); mat2 c = matrixCompMult(a, b); gl_FragColor = vec4(c[0][0], c[0][1], c[1][0], c[1][1]); }
