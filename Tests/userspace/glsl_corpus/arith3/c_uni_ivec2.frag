uniform ivec2 v;
void main(){ gl_FragColor = vec4(float(v.x)*0.1, float(v.y)*-0.1, float(v.x*v.y)*-0.01, 1.0); }
