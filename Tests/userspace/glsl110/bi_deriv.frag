varying vec4 v; varying vec2 w;
void main() { vec4 a = dFdx(v) + dFdy(v) + fwidth(v); float b = dFdx(w.x) + dFdy(w.y) + fwidth(w.x); vec2 c = dFdx(w) + dFdy(w) + fwidth(w); gl_FragColor = a + vec4(b) + c.xyxy; }
