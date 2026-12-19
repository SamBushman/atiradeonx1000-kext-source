
void main(){ ivec4 v = ivec4(1, 2, 3, 4); v.yz = ivec2(7, 8); v.w += 1; gl_FragColor = vec4(v) * 0.1; }
