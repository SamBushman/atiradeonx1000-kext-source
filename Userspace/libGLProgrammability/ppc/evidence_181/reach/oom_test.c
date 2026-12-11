/* oom_test.c - #181: enter the libstdc++ exception-specification path (check_exception_spec, si_class_type_info::__do_upcast)
 * by making the first malloc after arming return NULL, so operator new throws std::bad_alloc through its own
 * throw(std::bad_alloc) frame. Run under DYLD_INSERT_LIBRARIES=oom_malloc.dylib DYLD_FORCE_FLAT_NAMESPACE=1.
 * usage: oom_test LIB    (the process is expected to die in std::terminate: no catch handler exists in the image) */
#include <stdio.h>
#include <dlfcn.h>
#include <string.h>
#include <stdlib.h>
extern void oom_arm(int skip);
typedef void *(*mk_t)(int,int); typedef int (*comp_t)(void*,const char**,int,int,int);
int main(int argc,char**argv){
  void *h=dlopen(argv[1],RTLD_NOW|RTLD_LOCAL); if(!h){puts(dlerror());return 2;}
  void (*init)(void)=dlsym(h,"ShInitialize"); void *(*mkc)(int,int)=dlsym(h,"ShConstructCompiler");
  int (*comp)(void*,const char**,int,int,int)=dlsym(h,"ShCompile");
  if(init)init(); void *c=mkc(0,0); const char *src[1]={"void main(){ gl_Position = vec4(1.0); }"};
  int skip=argc>2?atoi(argv[2]):0; fflush(stdout); oom_arm(skip); comp(c,src,1,3,0); puts("returned (no OOM hit)"); return 0; }
