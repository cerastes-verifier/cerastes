int main(void)
{
    int n = 0;
#if __has_attribute(noreturn)
    n = 1;
#endif
#if __has_builtin(__builtin_expect)
    n = 2;
#endif
#if __has_feature(c_static_assert)
    n = 3;
#endif
#if __has_extension(c_alignas)
    n = 5;
#endif
#ifdef __has_attribute
    n = 6;
#endif
#if defined(__has_builtin)
    n = 7;
#endif
#ifdef __has_c_attribute
    n = 10;
#endif
#ifdef __is_identifier
    n = 11;
#endif
#ifdef __has_warning
    n = 12;
#endif
#ifdef __has_safe_buffers
    n = 13;
#endif
#ifdef __has_cpp_attribute
    n = 15;
#endif
#ifdef __has_feature
    n = 16;
#endif
#ifdef __has_ptrcheck
    n = 17;
#endif
#ifdef __has_bounds_safety_attributes
    n = 18;
#endif
#ifdef __building_module
    n = 19;
#endif
    return n;
}
