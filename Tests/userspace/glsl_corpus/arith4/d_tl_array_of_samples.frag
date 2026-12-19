uniform sampler2D tex; uniform vec4 u;
void main(){ float k[4]; k[0] = u.x; k[1] = u.y; k[2] = u.z; k[3] = u.w; vec3 s = vec3(0.0); for (int i = 0; i < 4; i++) s += texture2D(tex, vec2(k[i], k[3 - i])).xyz; gl_FragColor = vec4(s * 0.25, 1.0); }
