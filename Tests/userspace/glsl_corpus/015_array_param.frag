float sum(float a[3]){ return a[0]+a[1]+a[2]; } void main(){ float a[3]; a[0]=1.0;a[1]=2.0;a[2]=3.0; gl_FragColor=vec4(sum(a)); }
