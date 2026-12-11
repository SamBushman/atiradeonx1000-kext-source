uniform vec3 a, b, n; uniform vec2 p; uniform vec4 q; uniform float e;
void main() {
  float l = length(a) + distance(a, b) + dot(a, b) + length(p) + dot(q, q) + distance(q, q);
  vec3 c = cross(a, b) + normalize(a) + faceforward(a, b, n) + reflect(a, n) + refract(a, n, e);
  vec2 d = normalize(p) + reflect(p, p) + refract(p, p, e) + faceforward(p, p, p);
  vec4 f = normalize(q) + reflect(q, q) + refract(q, q, e) + faceforward(q, q, q);
  float h = length(vec3(1.0)) + dot(vec2(1.0), vec2(2.0));
  gl_Position = f + vec4(c, l) + vec4(d, h, 0.0) + ftransform();
}
