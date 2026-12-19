uniform vec4 u; uniform vec4 w;
void main(){ gl_FragColor = vec4(mod(u.z, 0.4)*2.0, floor(u.z*2.0)*0.25, fract(u.w*u.x*1.5), ceil(u.x*3.0)*0.2); }
