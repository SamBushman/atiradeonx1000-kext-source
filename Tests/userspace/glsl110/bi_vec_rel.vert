uniform vec4 a, b; uniform ivec4 ia, ib; uniform bvec4 ba, bb;
void main() {
  bvec4 r = lessThan(a, b); r = lessThanEqual(a, b); r = greaterThan(a, b); r = greaterThanEqual(a, b); r = equal(a, b); r = notEqual(a, b);
  bvec4 s = lessThan(ia, ib); s = equal(ia, ib); s = notEqual(ba, bb); s = equal(ba, bb);
  bool t = any(r) || all(s) || any(not(ba));
  mat3 m = matrixCompMult(mat3(1.0), mat3(2.0)); mat2 m2 = matrixCompMult(mat2(a), mat2(b)); mat4 m4 = matrixCompMult(mat4(a, b, a, b), mat4(1.0));
  gl_Position = vec4(float(t)) + m[1].xyzx + m2[0].xyxy + m4[3];
}
