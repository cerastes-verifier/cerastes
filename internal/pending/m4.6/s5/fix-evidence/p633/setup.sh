# runs in the container as root: the headers of the probes
mkdir -p /usr/local/include
cat > /usr/local/include/ul_exc.h <<'EOF'
static int ul_exc[2] = {1, 2, 3};
EOF
cat > /usr/local/include/ul_str.h <<'EOF'
static char ul_str[2] = "abc";
EOF
cat > /usr/local/include/ul_ok.h <<'EOF'
static inline int ul_ok(int x)
{
  return x;
}
EOF
cat > /usr/local/include/ul_marker.h <<'EOF'
static int ul_m;
# 7 "ul_marker.h"
EOF
cat > /usr/local/include/stdlib.h <<'EOF'
#define UL_STDLIB 1
#include_next <stdlib.h>
EOF
cat > /usr/include/zz_sys.h <<'EOF'
#include <ul_ok.h>
EOF
cat > /usr/include/zz_sys_exc.h <<'EOF'
#include <ul_exc.h>
EOF
cat > /usr/include/zz_dir.h <<'EOF'
static int zd;
#line 5
static int zd2;
# 7 "zz_dir.h"
EOF
cat > /usr/include/zz_pragma.h <<'EOF'
static int zp;
#pragma GCC system_header
static int zp2;
EOF
cat > /usr/local/include/ul_both.h <<'EOF'
#define UL_BOTH 1
EOF
cat > /usr/include/x86_64-linux-gnu/ul_both.h <<'EOF'
#define UL_BOTH 2
EOF
cat > /usr/include/x86_64-linux-gnu/ul_after.h <<'EOF'
#define UL_AFTER 1
EOF
