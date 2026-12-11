uniform float x; uniform vec3 v;
void main() {
  float a = radians(x) + degrees(x) + sin(x) + cos(x) + tan(x) + asin(x) + acos(x) + atan(x) + atan(x, 1.0);
  float b = pow(x, 2.0) + exp(x) + log(x) + exp2(x) + log2(x) + sqrt(x) + inversesqrt(x);
  vec3 c = sin(v) + cos(v) + tan(v) + asin(v) + acos(v) + atan(v) + atan(v, v) + radians(v) + degrees(v) + pow(v, v) + exp(v) + log(v) + exp2(v) + log2(v) + sqrt(v) + inversesqrt(v);
  gl_Position = vec4(a + b, c);
}
