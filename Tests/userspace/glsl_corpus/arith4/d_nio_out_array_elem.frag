void setv(out float v, float i) { v = i * 0.1; }
void main(){ float a[3]; for (int i = 0; i < 3; i++) setv(a[i], float(i)); gl_FragColor = vec4(a[0], a[1], a[2], 1.0); }
