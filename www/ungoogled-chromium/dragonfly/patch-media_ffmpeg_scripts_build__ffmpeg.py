--- media/ffmpeg/scripts/build_ffmpeg.py.orig
+++ media/ffmpeg/scripts/build_ffmpeg.py
@@ -46,6 +46,7 @@
     'linux': ['ia32', 'x64', 'noasm-x64', 'arm-neon', 'arm64', 'riscv64'],
     'openbsd': ['x64', 'arm64', 'ia32'],
     'freebsd': ['x64', 'arm64', 'ia32'],
+    'dragonfly': ['x64'],
     'mac': ['x64', 'arm64'],
     'win': ['ia32', 'x64', 'arm64'],
 }
@@ -129,7 +130,7 @@
 
 
 def GetDsoName(target_os, dso_name, dso_version):
-    if target_os in ('linux', 'linux-noasm', 'android', 'openbsd', 'freebsd'):
+    if target_os in ('linux', 'linux-noasm', 'android', 'openbsd', 'freebsd', 'dragonfly'):
         return 'lib%s.so.%s' % (dso_name, dso_version)
     elif target_os == 'mac':
         return 'lib%s.%s.dylib' % (dso_name, dso_version)
@@ -543,7 +544,7 @@
     # removing <sys/sysctl.h> soon, so this is needed to silence a deprecation
     # #warning which will be converted to an error via -Werror.
     # There is also no prctl.h
-    if target_os in ['linux', 'linux-noasm', 'openbsd', 'freebsd']:
+    if target_os in ['linux', 'linux-noasm', 'openbsd', 'freebsd', 'dragonfly']:
         pre_make_rewrites += [
             (
                 r'(#define HAVE_SYSCTL [01])',
@@ -734,6 +735,7 @@
         'all',
         'openbsd',
         'freebsd',
+        'dragonfly',
     ):
         parser.print_help()
         return 1
@@ -860,7 +862,7 @@
             ]
         )
 
-    if target_os in ('linux', 'linux-noasm', 'android', 'openbsd', 'freebsd'):
+    if target_os in ('linux', 'linux-noasm', 'android', 'openbsd', 'freebsd', 'dragonfly'):
         if target_arch == 'x64':
             if target_os == 'android':
                 configure_flags['Common'].extend(
@@ -1097,7 +1099,7 @@
             ]
         )
 
-    if 'win' not in target_os and 'android' not in target_os:
+    if 'win' not in target_os and 'android' not in target_os and 'dragonfly' not in target_os:
         configure_flags['Common'].extend(
             [
                 '--enable-pic',
@@ -1106,12 +1108,21 @@
                 '--ld=clang',
             ]
         )
+    else:
+        configure_flags['Common'].extend(
+            [
+                '--enable-pic',
+                '--cc=cc',
+                '--cxx=c++',
+                '--ld=cc',
+            ]
+        )
 
         # Clang Linux will use the first 'ld' it finds on the path, which will
         # typically be the system one, so explicitly configure use of Clang's
         # ld.lld, to ensure that things like cross-compilation and LTO work.
         # This does not work for ia32 and is always used on mac.
-        if target_arch != 'ia32' and target_os != 'mac':
+        if target_arch != 'ia32' and target_os != 'mac' and target_os != 'dragonfly':
             configure_flags['Common'].append('--extra-ldflags=-fuse-ld=lld')
 
     # Should be run on Mac, unless we're cross-compiling on Linux.
