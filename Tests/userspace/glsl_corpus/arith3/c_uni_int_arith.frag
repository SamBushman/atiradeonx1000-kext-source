uniform int i;
void main(){ gl_FragColor = vec4(float(i*3)*0.01, float(i/2)*0.1, float(i-10)*-0.1, 1.0); }
