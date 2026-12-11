const mat2 K2 = mat2(1.0, 2.0, 3.0, 4.0); const mat3 K3 = mat3(2.0); const mat4 K4 = mat4(K3);
const vec2 CV = K2 * vec2(1.0, 2.0); const mat2 KP = K2 * K2; const mat2 KN = -K2; const vec2 KR = vec2(1.0, 2.0) * K2;
void main() { gl_Position = vec4(CV, KP[1]) + vec4(KN[0], KR) + K4[0] + vec4(K3[2], 0.0); }
