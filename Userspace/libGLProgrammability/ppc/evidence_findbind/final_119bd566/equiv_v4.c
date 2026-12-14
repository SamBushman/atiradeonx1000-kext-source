/* v4 equivalence: arithmetic column hash/length == hash/length of the BUILT column name.
 * Corpus hash (Binding__SetName, part_007.c): this+0xc = sum over i<len of (int)*(char*)(name+i)  [plain char sum; char is signed on PPC Darwin]
 * length (+0x10) = strlen(name).  Binding__GetHash = hash - (hash/numBuckets)*numBuckets (unsigned).               */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
static void gl2_attribColumnName(char*buf,int cols,char*str,int col){int n=strlen(str);if(n>100)n=100;
 buf[0]='_';buf[1]='b';buf[2]='k';buf[3]='a';buf[4]=(char)('0'+cols);buf[5]='_';memcpy(buf+6,str,n);buf[6+n]='_';buf[7+n]=(char)('0'+col);buf[8+n]=0;}
static int sumhash(const char*s,int len){int h=0,i;for(i=0;i<len;i++)h+=(int)s[i];return h;}
int main(void){
 long ok=0,bad=0,badgt100=0,gt100=0; int len,C,J,t; char str[600],cn[700];
 signed char probe=(char)0x80; printf("char signed: %s ((int)(char)0x80 = %d)\n",probe<0?"yes":"NO",(int)probe);
 const int hb='_'+'b'+'k'+'a';
 srand(12345);
 for(len=0;len<=130;len++) for(t=0;t<400;t++){
   int i; for(i=0;i<len;i++){int r=rand()%4; str[i]= (r==0)? (char)(1+rand()%255) : (char)(33+rand()%94);} /* never NUL; includes high-bit */
   str[len]=0;
   if(t==0){for(i=0;i<len;i++)str[i]=(char)0xff;}      /* all 0xff (-1 each) */
   if(t==1){for(i=0;i<len;i++)str[i]=(char)0x80;}
   int ownHash=sumhash(str,len), ownLen=len;           /* what Binding__SetName stores */
   for(C=2;C<=4;C++)for(J=0;J<=3;J++){
     gl2_attribColumnName(cn,C,str,J);
     int realHash=sumhash(cn,strlen(cn)), realLen=strlen(cn);
     int ah=hb+('0'+C)+'_'+ownHash+'_'+('0'+J), al=ownLen+8;
     if(len>100){gt100++; if(ah!=realHash||al!=realLen)badgt100++; continue;}  /* >100: truncated, fallback path used (gate ownLen>100) */
     if(ah==realHash&&al==realLen)ok++; else bad++;
     /* bucket index too (unsigned modulo as GetHash) for several table sizes */
     {unsigned nb; for(nb=1;nb<=1031;nb=nb*2+1) if(((unsigned)ah%nb)!=((unsigned)realHash%nb)) bad++;}
   }}
 printf("len 0..100: C 2..4 x J 0..3 x 400 random names per length: equal %ld, different %ld\n",ok,bad);
 printf("len 101..130 (truncated to 100 by gl2_attribColumnName): %ld cases, arithmetic WOULD differ in %ld (=> fallback gate ownLen>100 needed and used)\n",gt100,badgt100);
 /* empty name */
 {char e[1]={0};gl2_attribColumnName(cn,2,e,0);printf("empty name: built \"%s\" hash %d len %d, arithmetic hash %d len %d\n",cn,sumhash(cn,strlen(cn)),(int)strlen(cn),hb+'2'+'_'+0+'_'+'0',8);}
 /* #336: suffix hash constant */
 {int col,badc=0;for(col=0;col<24;col++){char s[8];s[0]='.';s[1]='_';s[2]='b';s[3]='k';s[4]=(char)('2'+col%3);s[5]='c';s[6]=(char)('0'+(col%12)/3);s[7]=0;
   int real=sumhash(s,7);int ar=543+col%3+(col%12)/3; if(real!=ar)badc++;}
  printf("#336 7-char suffix sum == 543 + col%%3 + (col%%12)/3 for col 0..23: %s\n",badc?"MISMATCH":"all 24 equal");}
 return bad?1:0;}
