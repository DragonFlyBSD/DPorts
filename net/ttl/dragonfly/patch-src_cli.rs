--- src/cli.rs.orig
+++ src/cli.rs
@@ -387,13 +387,13 @@
             }
             // Interface binding is not supported on FreeBSD/NetBSD (no SO_BINDTODEVICE / IP_BOUND_IF).
             // Reject early rather than failing on every probe send at runtime.
-            #[cfg(any(target_os = "freebsd", target_os = "netbsd"))]
+            #[cfg(any(target_os = "freebsd", target_os = "dragonfly", target_os = "netbsd"))]
             {
                 return Err("Interface binding (-i) is not supported on this platform. \
                      Use --source-ip or run on Linux/macOS for interface binding."
                     .to_string());
             }
-            #[cfg(not(any(target_os = "freebsd", target_os = "netbsd")))]
+            #[cfg(not(any(target_os = "freebsd", target_os = "dragonfly", target_os = "netbsd")))]
             {
                 let _ = iface; // validated above; binding checked later
             }
