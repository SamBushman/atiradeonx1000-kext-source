uniform float u; void main(){ if (u < 0.5) { gl_FragColor=vec4(0.0); return; } gl_FragColor=vec4(1.0); }
