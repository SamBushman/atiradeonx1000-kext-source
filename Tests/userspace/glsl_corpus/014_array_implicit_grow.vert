varying vec4 v[4]; void main(){ v[0]=vec4(1.0); v[3]=vec4(2.0); gl_Position=v[0]+v[3]; }
