#extension GL_ARB_texture_rectangle : disable
uniform sampler2DRect s;
void main(){ gl_FragColor = shadow2DRect(s, vec3(1.0)); }
