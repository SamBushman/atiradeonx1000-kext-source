varying vec2 uv; uniform sampler2D vs; void main() { uv = gl_MultiTexCoord0.xy; gl_Position = texture2DLod(vs, uv, 0.0); }
