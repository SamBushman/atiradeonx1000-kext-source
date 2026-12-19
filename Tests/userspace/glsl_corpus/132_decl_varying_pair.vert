varying vec4 c; varying vec2 t; void main(){ c=gl_Color; t=gl_MultiTexCoord0.xy; gl_Position=ftransform(); }
