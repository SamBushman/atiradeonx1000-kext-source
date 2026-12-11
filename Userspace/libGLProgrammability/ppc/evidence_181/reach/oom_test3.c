/* oom_test2.c - #181: enter check_exception_spec / __si_class_type_info::__do_upcast.
 * operator new's only exception-spec frame region is its call of the new_handler (bctrl; landing pad -> __cxa_call_unexpected).
 * So: install a new_handler that throws (the image's own std::__throw_bad_alloc / __throw_logic_error, found by nm offsets), make malloc fail once
 * (dyld interpose, oom_malloc.dylib), and compile a shader. bad_alloc matches the spec; logic_error (si_class_type_info) does not -> check_exception_spec -> terminate.
 * usage: oom_test2 LIB MODE(bad|logic)  offsets for the sbs coverage image 4bda09b0 */
#include <stdio.h>
#include <stdlib.h>
#include <dlfcn.h>
extern void oom_arm(int skip); extern void PPParserCreate(void); extern void ShInitialize(void); extern void *ShConstructCompiler(int,int); extern int ShCompile(void*,const char**,int,int,int);
int main(int argc,char**argv){
  
  char *base=(char*)&PPParserCreate-0x1c60;
  void (*setnh)(void(*)(void))=(void(*)(void(*)(void)))(base+0xd4030);
  void (*hnd)(void)=(void(*)(void))(base+(argc>2&&argv[2][0]=='l'?0xc0e10:0xc0c60));
  void (*init)(void)=(void(*)(void))&ShInitialize; void *(*mkc)(int,int)=&ShConstructCompiler;
  int (*comp)(void*,const char**,int,int,int)=&ShCompile;
  if(init)init(); void *c=mkc(0,0); const char *src[1]={"void main(){ gl_Position = vec4(1.0); }"};
  setnh(hnd); fflush(stdout); oom_arm(0); comp(c,src,1,3,0); puts("returned (no OOM hit)"); return 0; }
