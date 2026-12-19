uniform vec4 u;
void main(){ bvec2 b = greaterThan(u.xy, vec2(0.5)); vec2 r = vec2(b.x ? 1.0 : 0.25, b.y ? 1.0 : 0.25); gl_FragColor = vec4(r, 0.0, 1.0); }
