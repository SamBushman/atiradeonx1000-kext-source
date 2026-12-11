float a = 1.0;
void main() { float a = 2.0; { float a = 3.0; { float a = 4.0; gl_Position = vec4(a); } gl_Position += vec4(a); } for (int a = 0; a < 2; a++) { float a = 1.0; } if (true) float b = 1.0; }
