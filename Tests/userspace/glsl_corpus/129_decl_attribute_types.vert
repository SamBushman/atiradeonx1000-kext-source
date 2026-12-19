attribute float a; attribute vec2 b; attribute vec3 c; attribute vec4 d; attribute mat4 m; void main(){ gl_Position=d+vec4(a,b,c.x)+m*vec4(1.0); }
