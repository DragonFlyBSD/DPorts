--- src/probe/interface.rs.orig
+++ src/probe/interface.rs
@@ -284,7 +284,7 @@
         })
     }
 
-    #[cfg(any(target_os = "freebsd", target_os = "netbsd"))]
+    #[cfg(any(target_os = "freebsd", target_os = "dragonfly", target_os = "netbsd"))]
     {
         let _ = (socket, info, ipv6); // Suppress unused warnings
         Err(anyhow!(
@@ -297,6 +297,7 @@
         target_os = "linux",
         target_os = "macos",
         target_os = "freebsd",
+        target_os = "dragonfly",
         target_os = "netbsd"
     )))]
     {
