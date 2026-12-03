set -e
sed -i 's/(r.msg.rfind("passes ", 0U) == 0U || r.msg.rfind("returns ", 0U) == 0U)/!(r.msg.rfind("passes ", 0U) == 0U || r.msg.rfind("returns ", 0U) == 0U)/' src/viper/selftest.cpp
git diff --stat
