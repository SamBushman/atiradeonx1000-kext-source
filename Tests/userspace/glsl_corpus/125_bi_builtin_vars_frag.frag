void main(){ gl_FragColor=gl_Color+gl_SecondaryColor+gl_FogFragCoord+gl_FragCoord*vec4(gl_FrontFacing?1.0:0.0); gl_FragDepth=gl_FragCoord.z; }
