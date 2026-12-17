--- src/libxfuse/mod.rs.orig
+++ src/libxfuse/mod.rs
@@ -52,7 +52,7 @@
 use cfg_if::cfg_if;
 
 cfg_if! {
-    if #[cfg(target_os = "freebsd")] {
+    if #[cfg(any(target_os = "freebsd", target_os = "dragonfly"))] {
         use libc::ENOATTR;
     } else if #[cfg(target_os = "linux")] {
         const ENOATTR: i32 = libc::ENODATA;
