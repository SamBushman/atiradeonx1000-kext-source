uniform float u; void main(){ float s = u; while (s < 4.0) s *= 2.0; gl_FragColor=vec4(s); }
