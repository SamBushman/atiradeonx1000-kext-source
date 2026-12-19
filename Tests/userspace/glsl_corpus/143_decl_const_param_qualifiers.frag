void f(in float a, out float b, inout float c, const in float d){ b=a; c+=d; } void main(){ float x,y=1.0; f(1.0,x,y,2.0); gl_FragColor=vec4(x+y); }
