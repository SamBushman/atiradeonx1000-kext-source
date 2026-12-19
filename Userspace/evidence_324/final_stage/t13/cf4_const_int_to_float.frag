#version 120
const float k=1; const float arr[2]=float[2](k,0.5); const int n=2; const float g=n;
void main(){ gl_FragColor=vec4(arr[0]*0.25,arr[1],g*0.25,1.0);}
