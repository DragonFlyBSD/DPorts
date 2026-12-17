--- xgboost/libpath.py.orig
+++ xgboost/libpath.py
@@ -52,7 +52,7 @@
             ]
         )
         dll_path = [os.path.join(p, "xgboost.dll") for p in dll_path]
-    elif sys.platform.startswith(("linux", "freebsd", "emscripten")):
+    elif sys.platform.startswith(("linux", "freebsd", "dragonfly", "emscripten")):
         dll_path = [os.path.join(p, "libxgboost.so") for p in dll_path]
     elif sys.platform == "darwin":
         dll_path = [os.path.join(p, "libxgboost.dylib") for p in dll_path]
