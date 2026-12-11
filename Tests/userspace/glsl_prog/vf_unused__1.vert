uniform vec4 used, unused1, unused2; varying vec4 live, dead1, dead2; attribute vec4 extra;
void main() { live = used; dead1 = unused1; dead2 = extra; gl_Position = ftransform(); }
