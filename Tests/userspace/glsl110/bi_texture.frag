uniform sampler1D s1; uniform sampler2D s2; uniform sampler3D s3; uniform samplerCube sc; uniform sampler1D s1b; uniform sampler2DShadow sh2; uniform sampler1DShadow sh1;
varying vec4 tc;
void main() {
  vec4 c = texture1D(s1, tc.x) + texture1DProj(s1, tc.xy) + texture1DProj(s1, tc) + texture2D(s2, tc.xy) + texture2DProj(s2, tc.xyz) + texture2DProj(s2, tc) + texture3D(s3, tc.xyz) + texture3DProj(s3, tc) + textureCube(sc, tc.xyz);
  c += texture1D(s1, tc.x, 1.0) + texture2D(s2, tc.xy, 2.0) + texture3D(s3, tc.xyz, 1.0) + textureCube(sc, tc.xyz, 1.0) + texture2DProj(s2, tc, 1.0);
  c += shadow2D(sh2, tc.xyz) + shadow1D(sh1, tc.xyz) + shadow2DProj(sh2, tc) + shadow1DProj(sh1, tc);
  gl_FragColor = c;
}
