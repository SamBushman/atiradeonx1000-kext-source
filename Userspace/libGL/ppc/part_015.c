#include "decls.h"

/* ===== OpenGL 2.1 backport (tiger-opengl2-backport #15): glUniformMatrix{2x3,3x2,2x4,4x2,3x4,4x3}fv =====
 * Not in the stock library. A GLSL 1.20 non-square matrix uniform is compiled to the structure uniform { vecR c0, c1, ...; } (one uniform location
 * per column, consecutive; glGetUniformLocation of the matrix name returns the first one), so these entry points upload the columns with
 * glUniform{R}fv. Element i of an array of matrices starts at location + i * columns. */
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
  float * source;
  
  for (element = 0; element < count; element = element + 1) {
    source = value + element * columns * rows;
    for (c = 0; c < columns; c = c + 1) {
      for (r = 0; r < rows; r = r + 1) {
        column[r] = (transpose != 0) ? source[r * columns + c] : source[c * rows + r];
      }
      if (rows == 2) { _glUniform2fv(location + element * columns + c,1,column); }
      else if (rows == 3) { _glUniform3fv(location + element * columns + c,1,column); }
      else { _glUniform4fv(location + element * columns + c,1,column); }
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
