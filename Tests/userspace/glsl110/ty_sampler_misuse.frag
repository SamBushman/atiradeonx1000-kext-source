uniform sampler2D s; uniform sampler2D s2 = 0;
void f(sampler2D p) { }
void main() { sampler2D t = s; float x = float(s); s = s2; vec4 c = texture2D(s, vec3(1.0)); gl_FragColor = c; }
