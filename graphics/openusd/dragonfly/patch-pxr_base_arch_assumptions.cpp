--- pxr/base/arch/assumptions.cpp.orig
+++ pxr/base/arch/assumptions.cpp
@@ -38,7 +38,11 @@
 #if defined(ARCH_OS_LINUX)
     return sysconf(_SC_LEVEL1_DCACHE_LINESIZE);
 #elif defined(ARCH_OS_FREEBSD)
+#if defined(__DragonFly__)
+    return 64; // no CACHE_LINE_SIZE in DragonFly's sys/param.h
+#else
     return CACHE_LINE_SIZE;
+#endif
 #elif defined(ARCH_OS_WASM_VM)
     return 64;
 #elif defined(ARCH_OS_DARWIN)
