--- src/plugins/score-plugin-vst/Vst/Loader.cpp.orig
+++ src/plugins/score-plugin-vst/Vst/Loader.cpp
@@ -109,6 +109,9 @@
 };
 using PluginLoader = AppleLoader;
 #elif __has_include(<dlfcn.h>)
+#ifdef __DragonFly__ // no RTLD_DEEPBIND here
+#define RTLD_DEEPBIND 0
+#endif
 struct LinuxLoader
 {
   static void* load(const char* name)
