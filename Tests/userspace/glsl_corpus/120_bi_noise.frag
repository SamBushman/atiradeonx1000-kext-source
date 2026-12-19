uniform vec2 u; void main(){ gl_FragColor=vec4(noise1(u.x),noise2(u),noise3(vec3(u,1.0)).xy); }
