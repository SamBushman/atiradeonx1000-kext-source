#version 120
varying vec4 c; invariant c; void main(){ c = gl_Color; gl_Position = ftransform(); }
