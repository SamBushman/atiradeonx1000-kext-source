varying vec4 col;
void main() { gl_FragColor = gl_Color + gl_SecondaryColor + gl_TexCoord[0] + vec4(gl_FogFragCoord) + gl_FragCoord + col; if (gl_FrontFacing) gl_FragColor.a = 0.5; gl_FragDepth = gl_FragCoord.z; gl_FragData[0] = gl_FragColor; gl_FragData[gl_MaxDrawBuffers - 1] = col; }
