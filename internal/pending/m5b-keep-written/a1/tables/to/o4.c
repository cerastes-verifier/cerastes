static const unsigned char blob[] = {
#embed "o4.bin"
};
unsigned char *get(void)
{
    static unsigned char local[] = {
#embed "o4.bin"
    };
    return local;
}
unsigned long long operator_none(void) { return 0; }
