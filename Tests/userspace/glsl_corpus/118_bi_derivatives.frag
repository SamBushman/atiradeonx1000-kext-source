varying float v; void main(){ gl_FragColor=vec4(dFdx(v)+dFdy(v)+fwidth(v)); }
