/* NPOT GL_TEXTURE_2D with GL_CLAMP_TO_BORDER / GL_CLAMP (fixed function), compared against a POT texture of the same content (#9). */
#include <GLUT/glut.h>
#include <stdio.h>
#include <stdlib.h>
#ifndef GL_CLAMP_TO_BORDER
#define GL_CLAMP_TO_BORDER 0x812D
#endif
static int fails = 0;
static void px(int x, int y, unsigned char *c) { glReadPixels(x, y, 1, 1, GL_RGBA, GL_UNSIGNED_BYTE, c); }
static void run(const char *name, int w, int h, GLenum wrap, GLenum mag, int *out)
{
  unsigned char *img = malloc(w * h * 4), c[4];
  int i, k = 0;
  GLuint t;
  float border[4] = { 0.f, 0.f, 1.f, 1.f };
  for (i = 0; i < w * h; i++) { img[i*4] = 255; img[i*4+1] = 0; img[i*4+2] = 0; img[i*4+3] = 255; }
  glClearColor(0, 0, 0, 1); glClear(GL_COLOR_BUFFER_BIT);
  glGenTextures(1, &t); glBindTexture(GL_TEXTURE_2D, t);
  glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, img);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, wrap); glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, wrap);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, mag); glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, mag);
  glTexParameterfv(GL_TEXTURE_2D, GL_TEXTURE_BORDER_COLOR, border);
  glEnable(GL_TEXTURE_2D);
  glBegin(GL_QUADS);
  glTexCoord2f(-0.5f, -0.5f); glVertex2f(-1, -1); glTexCoord2f(1.5f, -0.5f); glVertex2f(1, -1);
  glTexCoord2f(1.5f, 1.5f); glVertex2f(1, 1); glTexCoord2f(-0.5f, 1.5f); glVertex2f(-1, 1);
  glEnd();
  glDisable(GL_TEXTURE_2D);
  { int pts[5][2] = { {128,128}, {224,128}, {32,128}, {128,224}, {128,32} };
    for (i = 0; i < 5; i++) { px(pts[i][0], pts[i][1], c); out[k++] = c[0] / 128 * 4 + c[2] / 128 * 2 + c[1] / 128; } }
  printf("%s %dx%d: centre/right/left/top/bottom class %d %d %d %d %d (4 = red, 2 = blue, 0 = black)  glGetError 0x%04x\n", name, w, h, out[0], out[1], out[2], out[3], out[4], glGetError());
  glDeleteTextures(1, &t); free(img);
}
static void cmp(const char *name, GLenum wrap, GLenum filt)
{
  int a[5], b[5], i, ok = 1;
  run(name, 128, 64, wrap, filt, a); run(name, 100, 60, wrap, filt, b);
  for (i = 0; i < 5; i++) if (a[i] != b[i]) ok = 0;
  printf("  RESULT %s: NPOT == POT %s\n", name, ok ? "OK" : "WRONG");
  if (!ok) fails++;
}
static void display(void) {}
int main(int argc, char **argv)
{
  glutInit(&argc, argv); glutInitDisplayMode(GLUT_RGBA); glutInitWindowSize(256, 256); glutCreateWindow("npot border");
  glViewport(0, 0, 256, 256);
  printf("GL_RENDERER %s\n", glGetString(GL_RENDERER));
  cmp("clamp-to-border-nearest", GL_CLAMP_TO_BORDER, GL_NEAREST);
  cmp("clamp-to-border-linear", GL_CLAMP_TO_BORDER, GL_LINEAR);
  cmp("clamp-nearest", GL_CLAMP, GL_NEAREST);
  cmp("clamp-linear", GL_CLAMP, GL_LINEAR);
  cmp("clamp-to-edge-linear", GL_CLAMP_TO_EDGE, GL_LINEAR);
  printf("DONE fails=%d renderer-after=%s\n", fails, glGetString(GL_RENDERER));
  return 0;
}
