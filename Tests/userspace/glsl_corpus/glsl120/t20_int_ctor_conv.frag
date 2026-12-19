#version 120
void main(){ ivec2 i = ivec2(3, 4); vec2 f = vec2(i) / 8.0; float s = float(i.x + i.y) / 14.0; gl_FragColor = vec4(f, s, 1.0); }
