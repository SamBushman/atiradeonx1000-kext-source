#version 120
uniform float u;
void main(){ float x = (u>0.5) ? 1 : 0.5; vec2 y = (u>0.5) ? vec2(1.0) : vec2(0.25); gl_FragColor=vec4(x*0.5,y,1.0);}
