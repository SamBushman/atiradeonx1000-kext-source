#version 120
void main(){ gl_ClipVertex = gl_ModelViewMatrix * gl_Vertex; gl_Position = ftransform(); }
