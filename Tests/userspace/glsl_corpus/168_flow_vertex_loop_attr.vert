attribute vec4 p; uniform vec4 w[4]; void main(){ vec4 s = vec4(0.0); for (int i = 0; i < 4; i++) s += w[i]*p[i]; gl_Position=s; }
