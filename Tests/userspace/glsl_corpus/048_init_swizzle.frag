void main(){ vec4 v = vec4(1.0,2.0,3.0,4.0); vec2 w = v.zw; vec3 u = v.xxy; gl_FragColor=vec4(w,u.xy); }
