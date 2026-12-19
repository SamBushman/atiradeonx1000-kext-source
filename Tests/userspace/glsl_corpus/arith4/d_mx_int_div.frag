
void main(){ int a = 7; int b = 2; gl_FragColor = vec4(float(a / b), float(a / b + 1), float((a - 1) / b), float(b / a)) * 0.25; }
