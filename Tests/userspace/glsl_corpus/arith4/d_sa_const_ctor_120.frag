#version 120
struct S { float a; vec2 b; }; const S c[2] = S[2](S(0.25, vec2(0.5, 0.75)), S(0.125, vec2(0.375, 0.625)));
void main(){ gl_FragColor = vec4(c[0].a, c[1].b.y, c[0].b.x, c[1].a); }
