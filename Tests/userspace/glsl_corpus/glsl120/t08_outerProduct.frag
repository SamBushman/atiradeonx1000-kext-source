#version 120
void main(){ mat2x3 m = outerProduct(vec3(1.0,2.0,3.0), vec2(0.5,0.25)); gl_FragColor = vec4(m[0].y, m[1].z, m[0].z/2.0, m[1].x*4.0); }
