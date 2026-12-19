uniform sampler2D s; void main(){ gl_Position=texture2DLod(s, gl_Vertex.xy, 0.0)+gl_Vertex; }
