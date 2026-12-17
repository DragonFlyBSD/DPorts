--- src/deptree.rs.orig
+++ src/deptree.rs
@@ -124,7 +124,7 @@
             DepMode::LdCache => write!(f, "[ld.so.cache]"),
             #[cfg(target_os = "android")]
             DepMode::LdCache => write!(f, "[ld.config.txt]"),
-            #[cfg(target_os = "freebsd")]
+            #[cfg(any(target_os = "freebsd", target_os = "dragonfly"))]
             DepMode::LdCache => write!(f, "[ld-elf.so.hints]"),
             #[cfg(target_os = "openbsd")]
             DepMode::LdCache => write!(f, "[ld-so.hints]"),
