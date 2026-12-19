uniform mat3 a; uniform mat3 b; void main(){ gl_FragColor=vec4(matrixCompMult(a,b)[0],1.0); }
