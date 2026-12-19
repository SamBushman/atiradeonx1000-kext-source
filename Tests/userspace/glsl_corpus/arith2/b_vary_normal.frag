varying vec3 nrm;
void main(){ vec3 n = normalize(nrm); gl_FragColor = vec4(n*0.5+0.5, length(nrm)*0.5); }
