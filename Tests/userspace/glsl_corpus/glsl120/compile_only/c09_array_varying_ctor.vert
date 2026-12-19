#version 120
varying float v[2]; void main(){ float t[2] = float[2](0.5, 0.25); v[0] = t[0]; v[1] = t[1]; gl_Position = ftransform(); }
