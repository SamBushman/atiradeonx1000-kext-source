void main(){ float s = 0.0; for (int i = 0; i < 3; i++) for (int j = 0; j < 3; j++) s += float(i*j); gl_FragColor=vec4(s); }
