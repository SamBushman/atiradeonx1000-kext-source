
void main(){ if (gl_Color.r > 0.5) gl_FragColor = vec4(gl_Color.rgb * 0.5, 1.0); else gl_FragColor = vec4(0.0, 0.0, 1.0, 1.0); }
