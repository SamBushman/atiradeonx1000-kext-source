#include "decls.h"

/* ===== OpenGL 2.1 backport (tiger-opengl2-backport #15): glUniformMatrix{2x3,3x2,2x4,4x2,3x4,4x3}fv =====
 * Not in the stock library. A GLSL 1.20 non-square matrix uniform is compiled to the structure uniform { vecR c0, c1, ...; } (one uniform location
 * per column; glGetUniformLocation of the matrix name returns the first active column), so these entry points find the columns of the matrix at
 * `location` by name in the current program and upload each with glUniform{R}fv (columns the shader never reads are not uniforms and are skipped). */
/* The location of every column of the matrix whose first active column is at `location`: the active uniform at that location is named "m.cJ" (or
 * "m[n].cJ"); a column the shader never reads is not an active uniform, so the columns are looked up by name instead of assumed consecutive. */
int gl2_matrixColumnLocation(program, location, element, column)
  int program;
  int location;
  int element;
  int column;
{
  char name [160];
  char probe [192];
  int count;
  int i;
  int length;
  int size;
  unsigned int type;
  int n;
  int open;
  int index;
  
  count = 0;
  _glGetProgramiv(program,0x8b86,&count);
  for (i = 0; i < count; i = i + 1) {
    length = 0;
    size = 0;
    type = 0;
    name[0] = 0;
    _glGetActiveUniform(program,i,sizeof(name) - 1,&length,&size,&type,name);
    if (_glGetUniformLocation(program,name) != location) {
      continue;
    }
    /* strip the ".cJ" suffix */
    n = length;
    if ((n < 4) || (name[n - 3] != '.') || (name[n - 2] != 'c')) {
      return -1;
    }
    name[n - 3] = 0;
    /* "m[3]" (element 3 of an array of matrices): the element index moves by `element` */
    n = n - 3;
    open = -1;
    if ((n > 2) && (name[n - 1] == ']')) {
      for (index = n - 2; index >= 0 && name[index] != '['; index = index - 1) { }
      open = index;
    }
    if (open >= 0) {
      int base;
      int digits;
      base = 0;
      for (digits = open + 1; digits < n - 1; digits = digits + 1) {
        base = base * 10 + (name[digits] - '0');
      }
      name[open] = 0;
      for (digits = 0; name[digits] != 0; digits = digits + 1) { probe[digits] = name[digits]; }
      probe[digits++] = '[';
      {
        int value;
        char text [12];
        int t;
        value = base + element;
        t = 0;
        if (value == 0) { text[t++] = '0'; }
        while (value > 0) { text[t++] = (char)('0' + value % 10); value = value / 10; }
        while (t > 0) { probe[digits++] = text[--t]; }
      }
      probe[digits++] = ']';
      probe[digits] = 0;
    }
    else {
      for (digits = 0; name[digits] != 0; digits = digits + 1) { probe[digits] = name[digits]; }
      probe[digits] = 0;
    }
    for (n = 0; probe[n] != 0; n = n + 1) { }
    probe[n] = '.';
    probe[n + 1] = 'c';
    probe[n + 2] = (char)('0' + column);
    probe[n + 3] = 0;
    return _glGetUniformLocation(program,probe);
  }
  return -1;
}

void gl2_uploadColumns(location, count, transpose, value, columns, rows)
  int location;
  int count;
  unsigned char transpose;
  float * value;
  int columns;
  int rows;
{
  float column [4];
  int element;
  int c;
  int r;
  int program;
  int target;
  float * source;
  
  program = 0;
  _glGetIntegerv(0x8b8d,&program);
  if (program == 0) {
    return;
  }
  for (element = 0; element < count; element = element + 1) {
    source = value + element * columns * rows;
    for (c = 0; c < columns; c = c + 1) {
      target = gl2_matrixColumnLocation(program,location,element,c);
      if (target < 0) {
        continue;
      }
      for (r = 0; r < rows; r = r + 1) {
        column[r] = (transpose != 0) ? source[r * columns + c] : source[c * rows + r];
      }
      if (rows == 2) { _glUniform2fv(target,1,column); }
      else if (rows == 3) { _glUniform3fv(target,1,column); }
      else { _glUniform4fv(target,1,column); }
    }
  }
}

int _glUniformMatrix2x3fv(location, count, transpose, value)
  int location;
  int count;
  unsigned char transpose;
  float * value;
{
  gl2_uploadColumns(location,count,transpose,value,2,3);
  return 0;
}

int _glUniformMatrix3x2fv(location, count, transpose, value)
  int location;
  int count;
  unsigned char transpose;
  float * value;
{
  gl2_uploadColumns(location,count,transpose,value,3,2);
  return 0;
}

int _glUniformMatrix2x4fv(location, count, transpose, value)
  int location;
  int count;
  unsigned char transpose;
  float * value;
{
  gl2_uploadColumns(location,count,transpose,value,2,4);
  return 0;
}

int _glUniformMatrix4x2fv(location, count, transpose, value)
  int location;
  int count;
  unsigned char transpose;
  float * value;
{
  gl2_uploadColumns(location,count,transpose,value,4,2);
  return 0;
}

int _glUniformMatrix3x4fv(location, count, transpose, value)
  int location;
  int count;
  unsigned char transpose;
  float * value;
{
  gl2_uploadColumns(location,count,transpose,value,3,4);
  return 0;
}

int _glUniformMatrix4x3fv(location, count, transpose, value)
  int location;
  int count;
  unsigned char transpose;
  float * value;
{
  gl2_uploadColumns(location,count,transpose,value,4,3);
  return 0;
}
