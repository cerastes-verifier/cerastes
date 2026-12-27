// A user header with a lambda that nothing calls (record 0020, question 1608).
inline int in_header() { return (int)sizeof([] {}); }
