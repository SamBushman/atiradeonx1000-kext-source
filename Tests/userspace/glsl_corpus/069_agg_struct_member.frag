struct S{ vec3 c; float w; }; uniform S s; void main(){ gl_FragColor=vec4(s.c*s.w,1.0); }
