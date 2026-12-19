
void main(){ ivec3 iv = ivec3(1, 2, 3); for (int i = 0; i < 3; i++) iv += ivec3(i); gl_FragColor = vec4(vec3(iv) * 0.1, 1.0); }
