varying vec3 nrm;
void main(){ gl_Position = ftransform(); gl_TexCoord[0] = gl_MultiTexCoord0; nrm = gl_Normal; }
