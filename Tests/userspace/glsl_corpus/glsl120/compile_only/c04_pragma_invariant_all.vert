#version 120
#pragma STDGL invariant(all)
varying vec4 c; void main(){ c = gl_Color; gl_Position = ftransform(); }
