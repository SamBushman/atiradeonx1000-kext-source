#include <stdlib.h>
#include <unistd.h>
static int armed=-1;
void oom_arm(int skip){ armed=skip; }
static void *my_malloc(size_t n){
  if(armed==0){ armed=-1; write(2,"OOM injected\n",13); return NULL; }
  if(armed>0) armed--;
  return malloc(n); }
typedef struct { void *replacement; void *original; } interpose_t;
__attribute__((used)) static const interpose_t interposers[] __attribute__((section("__DATA,__interpose"))) = { { (void*)my_malloc, (void*)malloc } };
