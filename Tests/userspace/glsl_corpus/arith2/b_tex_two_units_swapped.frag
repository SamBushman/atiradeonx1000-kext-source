uniform sampler2D t0; uniform sampler2D t1; uniform vec4 u;
void main(){ gl_FragColor = texture2D(t0, u.xy)*0.5 + texture2D(t1, u.zw)*0.5; }
