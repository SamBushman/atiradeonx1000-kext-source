uniform float u; void main(){ float x = u > 0.5 ? 1.0 : vec2(0.0); gl_FragColor=vec4(x); }
