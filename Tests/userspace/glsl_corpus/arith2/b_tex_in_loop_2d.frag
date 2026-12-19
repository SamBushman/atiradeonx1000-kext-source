uniform sampler2D tex;
void main(){ float s = 0.0; for (int j = 0; j < 4; j++) for (int i = 0; i < 4; i++) s += texture2D(tex, vec2((float(i)+0.5)*0.25, (float(j)+0.5)*0.25)).y; gl_FragColor = vec4(s*0.0625, 0.0, 0.0, 1.0); }
