#version 120
uniform float w[5]; uniform vec4 v[3];
void main(){ gl_FragColor = vec4(float(w.length())/10.0, float(v.length())/10.0, 0.0, 1.0); }
