uniform float u; void main(){ float s = u; do { s += 1.0; } while (s < 4.0); gl_FragColor=vec4(s); }
