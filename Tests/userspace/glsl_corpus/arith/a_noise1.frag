uniform vec4 u; uniform vec4 w;
void main(){ gl_FragColor = vec4(noise1(u.x)*0.5+0.5, noise1(u.xy)*0.5+0.5 , noise1(u.xyz)*0.5+0.5, 1.0); }
