uniform mat3 nm; varying vec3 n; void main() { gl_FragColor = vec4(nm * n, 1.0); }
