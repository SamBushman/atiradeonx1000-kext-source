varying vec4 c; varying vec2 t; uniform sampler2D s; void main(){ gl_FragColor=c*texture2D(s,t); }
