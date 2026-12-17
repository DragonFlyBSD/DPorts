--- src/util/jit_code_buffer.cpp.orig
+++ src/util/jit_code_buffer.cpp
@@ -139,6 +139,10 @@
   // Linux does the right thing, allows us to not disturb an existing mapping.
   if (addr)
     flags |= MAP_FIXED_NOREPLACE;
+#elif defined(__DragonFly__)
+  // No MAP_EXCL here: hint with MAP_TRYFIXED, a different address is rejected below.
+  if (addr)
+    flags |= MAP_TRYFIXED;
 #elif defined(__FreeBSD__)
   // FreeBSD achieves the same with MAP_FIXED and MAP_EXCL.
   if (addr)
