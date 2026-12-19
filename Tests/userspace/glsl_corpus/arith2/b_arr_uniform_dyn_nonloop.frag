uniform float ua[4]; uniform int k;
void main(){ gl_FragColor = vec4(ua[k], ua[k+1], ua[3-k], 1.0); }
