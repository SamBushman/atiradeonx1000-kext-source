void main() { gl_FrontColor = gl_Color; gl_BackColor = gl_SecondaryColor; gl_TexCoord[0] = gl_MultiTexCoord0; gl_TexCoord[1] = gl_MultiTexCoord1; gl_FogFragCoord = 1.0; gl_Position = ftransform(); }
