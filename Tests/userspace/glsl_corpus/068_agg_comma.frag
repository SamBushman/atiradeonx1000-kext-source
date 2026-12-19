void main(){ float a = 1.0; float b = (a = 2.0, a + 1.0); gl_FragColor=vec4(b); }
