uniform vec3 a; uniform vec3 b; void main(){ gl_FragColor=vec4(length(a)+distance(a,b)+dot(a,b), cross(a,b)); } 
