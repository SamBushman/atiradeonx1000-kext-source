uniform sampler1D s1; uniform sampler2D s2; uniform sampler3D s3; uniform samplerCube sc; uniform sampler2DShadow sh2;
attribute vec4 pos;
void main() {
  vec4 c = texture1DLod(s1, pos.x, 1.0) + texture1DProjLod(s1, pos.xy, 1.0) + texture2DLod(s2, pos.xy, 1.0) + texture2DProjLod(s2, pos.xyz, 1.0) + texture3DLod(s3, pos.xyz, 1.0) + texture3DProjLod(s3, pos, 1.0) + textureCubeLod(sc, pos.xyz, 1.0) + shadow2DLod(sh2, pos.xyz, 0.0) + shadow2DProjLod(sh2, pos, 0.0);
  gl_Position = c;
}
