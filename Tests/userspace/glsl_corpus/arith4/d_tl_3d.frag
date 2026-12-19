uniform sampler3D tex3;
void main(){ vec4 s = vec4(0.0); for (int i = 0; i < 2; i++) s += texture3D(tex3, vec3(0.25, 0.75, (float(i) + 0.5) * 0.5)); gl_FragColor = s * 0.5; }
