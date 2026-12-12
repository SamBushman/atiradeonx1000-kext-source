#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <dlfcn.h>
#include <mach/mach.h>
#include <sys/mman.h>
#include <mach-o/dyld.h>
#include <mach-o/loader.h>
#define P(b,m) ((b)&(m)?"1":"0")
static void region(unsigned a,unsigned n){ unsigned end=a+n; while(a<end){ vm_address_t ad=a; vm_size_t sz=0; struct vm_region_basic_info_64 bi; mach_msg_type_number_t cnt=VM_REGION_BASIC_INFO_COUNT_64; mach_port_t on;
  kern_return_t kr=vm_region_64(mach_task_self(),&ad,&sz,VM_REGION_BASIC_INFO_64,(vm_region_info_t)&bi,&cnt,&on);
  if(kr){printf("  vm_region kr=%d at %x\n",kr,a);return;}
  printf("  region %08x-%08x prot r%s w%s x%s  max r%s w%s x%s  shared=%d reserved=%d\n",(unsigned)ad,(unsigned)(ad+sz),
   P(bi.protection,1),P(bi.protection,2),P(bi.protection,4),P(bi.max_protection,1),P(bi.max_protection,2),P(bi.max_protection,4),bi.shared,bi.reserved);
  a=ad+sz; } }
int main(int argc,char**argv){ void*h=dlopen(argv[1],RTLD_NOW|RTLD_LOCAL); if(!h){puts(dlerror());return 1;}
 const struct mach_header*mh=0; unsigned i; for(i=0;i<_dyld_image_count();i++){ const char*n=_dyld_get_image_name(i); if(strstr(n,argv[2])) mh=_dyld_get_image_header(i); }
 if(!mh){puts("image not found");return 1;} unsigned tv=0; const struct load_command*lc=(const struct load_command*)(mh+1); unsigned tlo=0,thi=0;
 for(i=0;i<mh->ncmds;i++,lc=(const struct load_command*)((char*)lc+lc->cmdsize)) if(lc->cmd==LC_SEGMENT){ const struct segment_command*sg=(const struct segment_command*)lc; if(!strcmp(sg->segname,"__TEXT")){ tv=sg->vmaddr; const struct section*sc=(const struct section*)(sg+1); unsigned q; for(q=0;q<sg->nsects;q++,sc++) if(!strcmp(sc->sectname,"__text")){ unsigned sl=(unsigned)mh-tv; tlo=sc->addr+sl; thi=sc->addr+sl+sc->size; } } }
 printf("%s: mh=%p text %x-%x\n",argv[1],(void*)mh,tlo,thi);
 unsigned lo=tlo&~0xfffu, hi=(thi+0xfffu)&~0xfffu; region(lo,hi-lo);
 int r=mprotect((void*)lo,hi-lo,PROT_READ|PROT_WRITE|PROT_EXEC); printf("mprotect RWX whole: r=%d errno=%d (%s)\n",r,errno,strerror(errno));
 unsigned a,bad=0,first=0; for(a=lo;a<hi;a+=0x1000) if(mprotect((void*)a,0x1000,PROT_READ|PROT_WRITE|PROT_EXEC)){ if(!bad) first=a; bad++; } printf("page-by-page RWX: failing %d of %u, first failing %x errno %d\n",bad,(hi-lo)/0x1000,first,errno);
 kern_return_t kr=vm_protect(mach_task_self(),lo,hi-lo,0,VM_PROT_READ|VM_PROT_WRITE|VM_PROT_EXECUTE|VM_PROT_COPY); printf("vm_protect(RWX|COPY) kr=%d\n",kr); kr=vm_protect(mach_task_self(),lo,hi-lo,0,VM_PROT_READ|VM_PROT_WRITE|VM_PROT_EXECUTE); printf("vm_protect(max=0,RWX) kr=%d\n",kr);
 kr=vm_protect(mach_task_self(),lo,hi-lo,0,VM_PROT_READ|VM_PROT_WRITE|VM_PROT_COPY); printf("vm_protect(RW|COPY) kr=%d\n",kr);
 region(lo,hi-lo); return 0; }
