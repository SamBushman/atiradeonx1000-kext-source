void main(){ gl_FragColor=gl_FrontMaterial.diffuse*gl_LightSource[0].diffuse+gl_LightModel.ambient+gl_TextureEnvColor[0]+gl_Fog.color; }
