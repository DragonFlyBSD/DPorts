--- build/config/linux/pkg-config.py.orig
+++ build/config/linux/pkg-config.py
@@ -143,7 +143,7 @@
     )
     (options, args) = parser.parse_args()
 
-    if not sys.platform.startswith(tuple(['linux', 'openbsd', 'freebsd'])):
+    if not sys.platform.startswith(tuple(['linux', 'openbsd', 'freebsd', 'dragonfly'])):
         if (
             sys.platform == 'darwin'
             and options.sysroot
