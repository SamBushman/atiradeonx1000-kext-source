#include <stdio.h>
#include <string.h>
#include <sys/time.h>
static double now(void){struct timeval t;gettimeofday(&t,0);return t.tv_sec*1e6+t.tv_usec;}
volatile int sink;
struct ent{int pad[2];char*name;int hash;int len;int pad2[10];struct ent*next;};
int main(void){ int N=300000,i,column; double t0,t1; unsigned nb=4; struct ent*tab[4]={0,0,0,0}; struct ent e; char suffix[8]; int baseHash=1500,baseLen=2,nameLen=2;
 e.name="x";e.hash=1;e.len=1;e.next=0;tab[0]=&e;
 for(int ncol=5;ncol<=24;ncol+=19){
 t0=now(); for(i=0;i<N;i++)for(column=0;column<ncol;column++){int hash,ci;
   suffix[0]='.';suffix[1]='_';suffix[2]='b';suffix[3]='k';suffix[4]=(char)('2'+column%3);suffix[5]='c';suffix[6]=(char)('0'+(column%12)/3);suffix[7]=0;
   hash=baseHash;for(ci=0;ci<7;ci++)hash+=(int)suffix[ci];
   struct ent*f=tab[(unsigned)hash%nb];while(f&&!(f->hash==hash&&f->len==nameLen+7))f=f->next;sink=(int)f;}
 t1=now(); printf("v6 loop %2d columns: %.3f us (%.4f/col)\n",ncol,(t1-t0)/N,(t1-t0)/N/ncol);
 t0=now(); for(i=0;i<N;i++)for(column=0;column<ncol;column++){int hash=baseHash+543+column%3+(column%12)/3;
   struct ent*f=tab[(unsigned)hash%nb];while(f&&!(f->hash==hash&&f->len==nameLen+7))f=f->next;sink=(int)f;}
 t1=now(); printf("v7 loop %2d columns: %.3f us (%.4f/col)\n",ncol,(t1-t0)/N,(t1-t0)/N/ncol);}
 return 0;}
