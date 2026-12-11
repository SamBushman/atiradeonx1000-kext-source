void main() { gl_FragColor = gl_Color + gl_TexCoord[0] + gl_TexCoord[1] + vec4(gl_FogFragCoord) + vec4(gl_FrontFacing ? 1.0 : 0.0); gl_FragDepth = gl_FragCoord.z; }
