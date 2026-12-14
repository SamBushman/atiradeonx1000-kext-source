/* component cost of the #338 suffix-column loop: microbench of the pieces, copied verbatim from part_008.c / part_027.c */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/time.h>
static double now(void){struct timeval t;gettimeofday(&t,0);return t.tv_sec*1e6+t.tv_usec;}
void gl2_attribColumnName(char*buf,int cols,char*str,int col){int n=strlen(str);if(n>100)n=100;
 buf[0]='_';buf[1]='b';buf[2]='k';buf[3]='a';buf[4]=(char)('0'+cols);buf[5]='_';memcpy(buf+6,str,n);buf[6+n]='_';buf[7+n]=(char)('0'+col);buf[8+n]=0;}
volatile int sink; volatile char *vp;
struct ent{int pad[2];char*name;int hash;int len;int pad2[10];struct ent*next;};
int main(int argc,char**argv){
 char *str=argc>1?argv[1]:"zzz"; int N=300000,i,c,j; char cn[128]; double t0,t1; unsigned nb=128;
 struct ent *tab[128]; struct ent e; memset(tab,0,sizeof tab); e.name="_bka3_m_1";e.hash=796;e.len=9;tab[796%nb]=&e;
 t0=now(); for(i=0;i<N;i++){for(j=0;j<4;j++)for(c=2;c<=4;c++){gl2_attribColumnName(cn,c,str,j);sink=cn[8];}} t1=now();
 printf("A name build x12            : %.3f us per 12 columns (%.4f/col)\n",(t1-t0)/N,(t1-t0)/N/12);
 gl2_attribColumnName(cn,3,str,1);
 t0=now(); for(i=0;i<N;i++){for(j=0;j<12;j++){int h=0,ci;for(ci=0;cn[ci]!=0;ci++)h+=(int)cn[ci];sink=h+ci;}} t1=now();
 printf("B hash loop x12             : %.3f us per 12 (%.4f/col)\n",(t1-t0)/N,(t1-t0)/N/12);
 t0=now(); for(i=0;i<N;i++){for(j=0;j<12;j++){unsigned h=796+j; struct ent*f=tab[h%nb]; while(f&&!(f->hash==(int)h&&f->len==9&&strncmp(f->name,cn,f->len)==0))f=f->next; sink=(int)f;}} t1=now();
 printf("C mod+bucket+chain x12      : %.3f us per 12 (%.4f/col)\n",(t1-t0)/N,(t1-t0)/N/12);
 t0=now(); for(i=0;i<N;i++){for(j=0;j<12;j++){gl2_attribColumnName(cn,2+j%3,str,j/3);int h=0,ci;for(ci=0;cn[ci]!=0;ci++)h+=(int)cn[ci];unsigned uh=(unsigned)h;struct ent*f=tab[uh%nb];while(f&&!(f->hash==h&&f->len==ci&&strncmp(f->name,cn,f->len)==0))f=f->next;sink=(int)f;}} t1=now();
 printf("D full column x12           : %.3f us per 12 (%.4f/col)\n",(t1-t0)/N,(t1-t0)/N/12);
 t0=now(); for(i=0;i<N;i++){void*p=malloc(0x38);void*q=malloc(strlen(str)+1);vp=q;free(q);free(p);} t1=now();
 printf("E probe malloc/free pair (0x38 + name) : %.3f us\n",(t1-t0)/N);
 t0=now(); {int ownHash=0,k; for(k=0;str[k];k++)ownHash+=str[k]; int ownLen=k; int hb='_'+'b'+'k'+'a';
 for(i=0;i<N;i++){for(j=0;j<12;j++){int cc=2+j%3,col=j/3;int h=hb+('0'+cc)+'_'+ownHash+'_'+('0'+col);int ci=ownLen+8;unsigned uh=(unsigned)h;struct ent*f=tab[uh%nb];
   while(f&&!(f->hash==h&&f->len==ci)) f=f->next; sink=(int)f;}}} t1=now();
 printf("F arithmetic hash+len, name built only on hash/len match x12: %.3f us per 12 (%.4f/col)\n",(t1-t0)/N,(t1-t0)/N/12);
 return 0;}
