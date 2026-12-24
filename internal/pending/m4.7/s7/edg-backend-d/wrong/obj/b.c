int count(void);
#define F count
#pragma redefine_extname F pub
int count(void) { return 0; }
int main(void) { return count(); }
