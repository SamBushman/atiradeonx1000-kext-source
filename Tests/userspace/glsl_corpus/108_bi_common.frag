uniform vec3 u; void main(){ gl_FragColor=vec4(abs(u)+sign(u)+floor(u)+ceil(u)+fract(u)+mod(u,2.0)+min(u,1.0)+max(u,0.0)+clamp(u,0.0,1.0)+mix(u,u,0.5)+step(0.5,u)+smoothstep(0.0,1.0,u),1.0); }
