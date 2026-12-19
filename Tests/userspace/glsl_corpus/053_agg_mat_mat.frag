uniform mat3 a; uniform mat3 b; void main(){ mat3 c = a*b; gl_FragColor=vec4(c[0],1.0); }
