uniform mat2 ma[3];
void main(){ mat2 m = mat2(1.0); for (int i = 0; i < 3; i++) m = m * ma[i]; gl_FragColor = vec4(m[0], m[1]); }
