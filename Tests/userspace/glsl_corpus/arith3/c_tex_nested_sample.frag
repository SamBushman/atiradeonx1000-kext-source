uniform sampler2D tex;
void main(){ vec4 a = texture2D(tex, vec2(0.125, 0.125)); gl_FragColor = texture2D(tex, a.xy*0.0 + vec2(0.625, 0.375)); }
