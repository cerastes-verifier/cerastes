cd /work/cerastes; . build/env.sh
ls -la build/s52/b/
"$CERASTES_JAVA" -Xss128m "-Xmx2g" -cp "$SILICON_JAR" viper.silicon.SiliconRunner --z3Exe "$Z3_EXE" build/s52/b/cell2_time.vpr 2>&1 | tail -5
