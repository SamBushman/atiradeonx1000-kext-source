
void main(){ ivec4 iv = ivec4(3, 1, 2, 0); float a[4]; a[0] = 0.1; a[1] = 0.2; a[2] = 0.3; a[3] = 0.4; vec4 r = vec4(0.0); for (int i = 0; i < 4; i++) r[i] = a[iv[i]]; gl_FragColor = r; }
