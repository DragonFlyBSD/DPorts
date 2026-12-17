--- tools/gn/build/target.py.orig
+++ tools/gn/build/target.py
@@ -91,6 +91,8 @@
       self._platform = 'netbsd'
     elif self._platform.startswith('openbsd'):
       self._platform = 'openbsd'
+    elif self._platform.lower().startswith('dragonfly'):
+      self._platform = 'dragonfly'
     elif self._platform.startswith('haiku'):
       self._platform = 'haiku'
     elif self._platform.startswith('sunos'):
@@ -108,7 +110,7 @@
   def known_platforms():
     return [
         'linux', 'darwin', 'mingw', 'msys', 'msvc', 'aix', 'fuchsia', 'freebsd',
-        'netbsd', 'openbsd', 'haiku', 'solaris', 'zos', 'serenity'
+        'netbsd', 'openbsd', 'haiku', 'solaris', 'zos', 'serenity', 'dragonfly'
     ]
 
   def platform(self):
@@ -147,7 +149,7 @@
   def is_posix(self):
     return self._platform in [
         'linux', 'freebsd', 'darwin', 'aix', 'openbsd', 'haiku', 'solaris',
-        'msys', 'netbsd', 'serenity'
+        'msys', 'netbsd', 'serenity', 'dragonfly'
     ]
 
   def is_zos(self):
