void split(vec4 v, out vec2 a, out vec2 b){ a=v.xy; b=v.zw; } void main(){ vec2 a,b; split(vec4(1.0),a,b); gl_FragColor=vec4(a,b); }
