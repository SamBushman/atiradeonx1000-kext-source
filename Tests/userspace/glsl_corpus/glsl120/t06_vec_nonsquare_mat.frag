#version 120
void main(){ mat2x3 m = mat2x3(1.0,2.0,3.0, 4.0,5.0,6.0); vec2 r = vec3(1.0,0.0,2.0) * m; gl_FragColor = vec4(r/16.0, 0.0, 1.0); }
