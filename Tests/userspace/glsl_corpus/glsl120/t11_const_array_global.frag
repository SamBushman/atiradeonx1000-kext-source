#version 120
const float tab[4] = float[4](0.1,0.2,0.3,0.4);
void main(){ gl_FragColor = vec4(tab[0],tab[1],tab[2],tab[3]); }
