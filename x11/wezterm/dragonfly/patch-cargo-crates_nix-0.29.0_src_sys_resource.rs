--- cargo-crates/nix-0.29.0/src/sys/resource.rs.orig
+++ cargo-crates/nix-0.29.0/src/sys/resource.rs
@@ -97,7 +97,7 @@
 
         #[cfg(any(
             linux_android,
-            target_os = "freebsd",
+            freebsdlike,
             netbsdlike,
             target_os = "aix",
         ))]
