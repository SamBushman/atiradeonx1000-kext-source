uniform bool ub; uniform bvec3 uv;
void main() { bool a = ub && true; bool b = ub || false; bool c = ub ^^ true; bool d = !ub; bvec3 x = not(uv); gl_Position = vec4(float(a), float(b), float(c), float(d && any(x) || all(uv))); }
