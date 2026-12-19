uniform vec4 u; uniform vec4 w;
void main(){ int a = 7; int b = 2; gl_FragColor = vec4(float(a/b)*0.25, float(a - b*(a/b))*0.25, float(a*b)*0.05, float(a+b)*0.1); }
