--- rufs/src/lib.rs.orig
+++ rufs/src/lib.rs
@@ -6,7 +6,7 @@
 mod inode;
 mod ufs;
 
-#[cfg(any(target_os = "freebsd", target_os = "openbsd", target_os = "macos"))]
+#[cfg(any(target_os = "dragonfly", target_os = "freebsd", target_os = "openbsd", target_os = "macos"))]
 pub const ENOATTR: i32 = libc::ENOATTR;
 #[cfg(target_os = "linux")]
 pub const ENOATTR: i32 = libc::ENODATA;
