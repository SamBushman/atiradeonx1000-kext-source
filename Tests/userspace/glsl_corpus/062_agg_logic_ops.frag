uniform bool a; uniform bool b; void main(){ bool c = a && b || !a ^^ b; gl_FragColor=vec4(c ? 1.0 : 0.0); }
