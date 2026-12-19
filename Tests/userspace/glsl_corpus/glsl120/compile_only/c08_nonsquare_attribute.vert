#version 120
attribute mat2x3 m; void main(){ gl_Position = vec4(m * vec2(1.0), 1.0); }
