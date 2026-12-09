/* OpenGL 2.1 backport (tiger-opengl2-backport #15): declarations for the non-square matrix API that the Tiger SDK <OpenGL/gl.h> lacks.
 * Include after <OpenGL/gl.h>. The functions are exported by the rebuilt libGL (Userspace/libGL/ppc/part_015.c); on a stock libGL they do not exist,
 * so look them up with dlsym(RTLD_DEFAULT, "glUniformMatrix2x3fv") when the program must also run there. */
#ifndef GL2_MATRIX_H
#define GL2_MATRIX_H

#include <OpenGL/gl.h>

#ifdef __cplusplus
extern "C" {
#endif

/* glGetActiveUniform types of the non-square matrices (CxR = C columns, R rows) */
#ifndef GL_FLOAT_MAT2x3
#define GL_FLOAT_MAT2x3 0x8B65
#define GL_FLOAT_MAT2x4 0x8B66
#define GL_FLOAT_MAT3x2 0x8B67
#define GL_FLOAT_MAT3x4 0x8B68
#define GL_FLOAT_MAT4x2 0x8B69
#define GL_FLOAT_MAT4x3 0x8B6A
#endif

extern void glUniformMatrix2x3fv(GLint location, GLsizei count, GLboolean transpose, const GLfloat *value);
extern void glUniformMatrix3x2fv(GLint location, GLsizei count, GLboolean transpose, const GLfloat *value);
extern void glUniformMatrix2x4fv(GLint location, GLsizei count, GLboolean transpose, const GLfloat *value);
extern void glUniformMatrix4x2fv(GLint location, GLsizei count, GLboolean transpose, const GLfloat *value);
extern void glUniformMatrix3x4fv(GLint location, GLsizei count, GLboolean transpose, const GLfloat *value);
extern void glUniformMatrix4x3fv(GLint location, GLsizei count, GLboolean transpose, const GLfloat *value);

#ifdef __cplusplus
}
#endif
#endif
