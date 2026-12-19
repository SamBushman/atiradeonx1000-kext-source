uniform float u; void main(){ gl_FragColor=vec4(exp(u),log(u+1.0),exp2(u),log2(u+1.0)+sqrt(u)+inversesqrt(u+1.0)); }
