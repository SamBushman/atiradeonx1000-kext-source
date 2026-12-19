uniform vec4 u; uniform vec4 w;
void main(){ gl_FragColor = vec4(asin(w.x)/3.14159265, acos(w.y)/3.14159265, atan(u.z)/3.14159265, atan(u.y, u.x)/3.14159265); }
