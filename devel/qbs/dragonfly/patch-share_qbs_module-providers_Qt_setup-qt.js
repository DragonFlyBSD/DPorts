--- share/qbs/module-providers/Qt/setup-qt.js.orig
+++ share/qbs/module-providers/Qt/setup-qt.js
@@ -76,6 +76,8 @@
         return "macos";
     if (mkspec.startsWith("freebsd-"))
         return "freebsd";
+    if (mkspec.startsWith("dragonfly-")) // qbs calls DragonFly freebsd
+        return "freebsd";
     if (mkspec.startsWith("haiku-"))
         return "haiku";
     if (mkspec.startsWith(("hpux-")) || mkspec.startsWith(("hpuxi-")))
