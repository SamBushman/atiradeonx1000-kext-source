uniform float x; uniform vec2 v2; uniform vec3 v3; uniform vec4 v4;
void main() { float a = noise1(x) + noise1(v2) + noise1(v3) + noise1(v4); vec2 b = noise2(x) + noise2(v2) + noise2(v3) + noise2(v4); vec3 c = noise3(x) + noise3(v2) + noise3(v3) + noise3(v4); vec4 d = noise4(x) + noise4(v2) + noise4(v3) + noise4(v4); gl_Position = d + vec4(c, a) + b.xyxy; }
