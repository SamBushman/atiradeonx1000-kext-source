uniform vec4 u;
void main(){ float s=u.y*float(1)+u.y*float(2)+u.y*float(3); gl_FragColor = vec4(s*0.1, 0.0, 0.0, 1.0); }
