void asm_out(void) { static int s_asm_out; __asm__("" : "=m"(s_asm_out)); }
void asm_in_m(void) { static int s_asm_in; __asm__ __volatile__("" : : "m"(s_asm_in)); }
void asm_reg(void) { static int s_asm_reg; __asm__("" : "+r"(s_asm_reg)); }
