uniform vec4 u[8];
void main() { vec4 t0=u[0],t1=u[1],t2=u[2],t3=u[3],t4=u[4],t5=u[5],t6=u[6],t7=u[7]; vec4 a=t0*t1,b=t1*t2,c=t2*t3,d=t3*t4,e=t4*t5,f=t5*t6,g=t6*t7,h=t7*t0; vec4 i=a+b,j=c+d,k=e+f,l=g+h,m=i*j,n=k*l,o=m+n,p=a*h+b*g+c*f+d*e; gl_Position = o*p+i*k+j*l+m*n; }
