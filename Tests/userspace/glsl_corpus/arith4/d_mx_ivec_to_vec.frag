
void main(){ ivec3 a = ivec3(5, 6, 7); vec3 f = vec3(a) * 0.125; int k = 3; gl_FragColor = vec4(f.xy, float(k) * 0.125, 1.0); }
