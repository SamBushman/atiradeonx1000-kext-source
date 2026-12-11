const float a = 1.0 + 2.0 * 3.0 - 4.0 / 5.0; const int b = 7 / 2 + 7 % 3 - -3; const bool c = (1.0 < 2.0) && !(3 == 4) || false ^^ true; const vec3 d = vec3(1.0, 2.0, 3.0) * 2.0 + vec3(1.0); const vec4 e = vec4(d, a) + vec4(1.0);
const float f = dot(d, d) + length(d) + e.w; const vec3 g = normalize(d) + cross(d, d) + floor(d) + abs(-d) + sqrt(d) + min(d, d) + max(d, 1.0) + clamp(d, 0.0, 1.0) + mix(d, d, 0.5);
const bvec3 h = lessThan(d, g); const float k = float(b) + float(c) + sin(0.5) + cos(0.5) + pow(2.0, 3.0) + exp(1.0) + log(2.0);
const ivec2 m = ivec2(3, 4) * 2 + ivec2(1); const int n = m.x * m.y;
void main() { gl_Position = e + vec4(g, f) + vec4(float(n), k, float(h.x), a + float(b)); }
