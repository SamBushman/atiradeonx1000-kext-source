invariant gl_Position; invariant varying vec4 col; varying vec4 col2; invariant col2;
void main() { col = vec4(1.0); col2 = vec4(2.0); gl_Position = col + col2; }
