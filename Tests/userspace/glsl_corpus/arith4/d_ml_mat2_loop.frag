
void main(){ mat2 m = mat2(1.0); for (int i = 0; i < 3; i++) m = m * mat2(1.0, 0.5, 0.0, 1.0); gl_FragColor = vec4(m[0], m[1]) * 0.5; }
