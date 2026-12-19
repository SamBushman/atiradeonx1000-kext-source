varying vec4 va; varying float vb;
void main(){ gl_Position = ftransform(); gl_TexCoord[0] = gl_MultiTexCoord0; va = gl_MultiTexCoord1; vb = gl_Color.r + gl_Color.g; }
