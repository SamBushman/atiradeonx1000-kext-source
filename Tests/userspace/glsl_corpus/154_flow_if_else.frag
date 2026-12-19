uniform float u; void main(){ if (u > 0.5) gl_FragColor=vec4(1.0); else if (u > 0.25) gl_FragColor=vec4(0.5); else gl_FragColor=vec4(0.0); }
