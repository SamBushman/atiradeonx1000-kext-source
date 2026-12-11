#line 40
void main() {
  float a = float(__LINE__);
  float b = float(__FILE__);
  float c = float(__VERSION__);
  gl_Position = vec4(a, b, c, 1.0);
}
