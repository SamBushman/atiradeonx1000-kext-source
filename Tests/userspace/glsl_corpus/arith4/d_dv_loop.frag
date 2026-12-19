
void main(){ float s = 0.0; for (int i = 0; i < 3; i++) s += dFdx(float(i) * gl_TexCoord[0].s); gl_FragColor = vec4(s * 8.0, 0.0, 0.0, 1.0); }
