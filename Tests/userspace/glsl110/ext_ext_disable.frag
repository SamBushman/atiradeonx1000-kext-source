#extension GL_ARB_texture_rectangle : disable
uniform sampler2DRect s;
void main(){ gl_FragColor = texture2DRect(s, vec2(1.0)); }
