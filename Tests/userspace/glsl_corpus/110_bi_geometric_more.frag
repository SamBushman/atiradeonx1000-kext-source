uniform vec3 a; uniform vec3 b; void main(){ gl_FragColor=vec4(normalize(a)+faceforward(a,b,a)+reflect(a,b)+refract(a,b,0.5),1.0); }
