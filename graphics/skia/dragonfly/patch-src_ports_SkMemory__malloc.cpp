--- src/ports/SkMemory_malloc.cpp.orig
+++ src/ports/SkMemory_malloc.cpp
@@ -15,6 +15,8 @@
 
 #if defined(SK_BUILD_FOR_MAC) || defined(SK_BUILD_FOR_IOS)
 #include <malloc/malloc.h>
+#elif defined(__DragonFly__)
+// No <malloc.h>; <cstdlib> declares malloc_usable_size().
 #elif defined(SK_BUILD_FOR_ANDROID) || defined(SK_BUILD_FOR_UNIX)
 #include <malloc.h>
 #elif defined(SK_BUILD_FOR_WIN)
