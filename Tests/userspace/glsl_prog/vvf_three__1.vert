varying vec4 color; vec4 tone(vec4 c);
void main() { color = tone(gl_Color); gl_Position = ftransform(); }
