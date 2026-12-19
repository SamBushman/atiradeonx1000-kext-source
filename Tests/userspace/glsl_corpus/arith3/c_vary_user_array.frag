varying vec4 va; varying float vb;
void main(){ gl_FragColor = vec4(va.xy, vb*0.5, va.w*0.25); }
