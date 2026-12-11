const float a = 1.0 / 0.0; const int b = 1 / 0; const int c = 1 % 0; const float d = sqrt(-1.0); const float e = log(0.0); const float f = asin(2.0); const float g = acos(-2.0); const float h = pow(0.0, 0.0); const float i = pow(-1.0, 0.5); const int j = int(1e20);
void main() { gl_Position = vec4(a + b + c + d + e + f + g + h + i + float(j)); }
