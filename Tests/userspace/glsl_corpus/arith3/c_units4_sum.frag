uniform sampler2D t0; uniform sampler2D t1; uniform sampler2D t2; uniform sampler2D t3;
void main(){ gl_FragColor = (texture2D(t0, vec2(0.125)) + texture2D(t1, vec2(0.375)) + texture2D(t2, vec2(0.625)) + texture2D(t3, vec2(0.875)))*0.25; }
