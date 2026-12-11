attribute vec4 a; attribute mat2 am; attribute float af;
varying vec4 col; varying float fogc;
void main() {
  gl_Position = gl_ModelViewProjectionMatrix * gl_Vertex + gl_ProjectionMatrix[0] + gl_ModelViewMatrix[1] + gl_TextureMatrix[0][0] + vec4(gl_NormalMatrix[0], 0.0);
  gl_FrontColor = gl_Color + gl_SecondaryColor; gl_BackColor = gl_Color; gl_FrontSecondaryColor = gl_SecondaryColor; gl_BackSecondaryColor = gl_SecondaryColor;
  gl_TexCoord[0] = gl_MultiTexCoord0 + gl_MultiTexCoord7; gl_FogFragCoord = gl_FogCoord; gl_PointSize = gl_Point.size + gl_Point.sizeMin; gl_ClipVertex = gl_Vertex;
  vec3 n = gl_Normal; col = a + vec4(am[0], af, 1.0) + vec4(gl_Fog.density, gl_FrontMaterial.shininess, gl_LightSource[0].spotExponent, gl_LightModel.ambient.x) + gl_FrontLightProduct[0].ambient + gl_ClipPlane[0] + gl_TextureEnvColor[0] + gl_EyePlaneS[0] + gl_ObjectPlaneT[1];
  fogc = gl_FogFragCoord + float(gl_MaxLights + gl_MaxClipPlanes + gl_MaxTextureUnits + gl_MaxTextureCoords + gl_MaxVertexAttribs + gl_MaxVertexUniformComponents + gl_MaxVaryingFloats + gl_MaxVertexTextureImageUnits + gl_MaxCombinedTextureImageUnits + gl_MaxTextureImageUnits + gl_MaxFragmentUniformComponents + gl_MaxDrawBuffers);
}
