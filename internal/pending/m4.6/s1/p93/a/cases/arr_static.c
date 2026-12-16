int f(void) { static char s[] = "abc"; static char t[8] = "ab"; return s[0] + t[0]; }
