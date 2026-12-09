/* glsl_dump FILE [vs|fs] : compile+link a GLSL fragment (default) shader from FILE and print the info logs (with `#pragma debug(on)` in the source the compiler appends its stream dump). */
#include <GLUT/glut.h>
#include <stdio.h>
#include <stdlib.h>
int main(int argc, char **argv)
{
  FILE *f; char *src; long n; GLhandleARB vs, fs, prog; char log[65536]; GLsizei len; const GLcharARB *p;
  const char *vsrc = "void main(){ gl_Position = ftransform(); gl_FrontColor = gl_Color; }";
  glutInit(&argc, argv); glutInitDisplayMode(GLUT_RGBA | GLUT_DEPTH); glutCreateWindow("d");
  f = fopen(argv[1], "rb"); fseek(f, 0, SEEK_END); n = ftell(f); fseek(f, 0, SEEK_SET); src = malloc(n + 1); fread(src, 1, n, f); src[n] = 0; fclose(f);
  vs = glCreateShaderObjectARB(GL_VERTEX_SHADER_ARB); p = vsrc; glShaderSourceARB(vs, 1, &p, 0); glCompileShaderARB(vs);
  fs = glCreateShaderObjectARB(GL_FRAGMENT_SHADER_ARB); p = src; glShaderSourceARB(fs, 1, &p, 0); glCompileShaderARB(fs);
  glGetInfoLogARB(fs, sizeof log, &len, log); printf("== FS log (%d):\n%s\n", (int)len, log);
  prog = glCreateProgramObjectARB(); glAttachObjectARB(prog, vs); glAttachObjectARB(prog, fs); glLinkProgramARB(prog);
  glGetInfoLogARB(prog, sizeof log, &len, log); printf("== link log (%d):\n%s\n", (int)len, log);
  return 0;
}
