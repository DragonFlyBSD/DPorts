--- framework_lib/src/smbios.rs.orig
+++ framework_lib/src/smbios.rs
@@ -12,7 +12,7 @@
 #[cfg(not(feature = "uefi"))]
 use std::sync::Mutex;
 
-#[cfg(target_os = "freebsd")]
+#[cfg(any(target_os = "freebsd", target_os = "dragonfly"))]
 use std::io::{Read, Seek, SeekFrom};
 
 /// Current platform. Won't ever change during the program's runtime
@@ -110,7 +110,7 @@
     }
 
     // Don't need to parse SMBIOS on FreeBSD, can just read kenv
-    #[cfg(target_os = "freebsd")]
+    #[cfg(any(target_os = "freebsd", target_os = "dragonfly"))]
     if let Ok(maker) = kenv_get("smbios.system.maker") {
         return maker == "Framework";
     }
@@ -130,7 +130,7 @@
 
 pub fn get_product_name() -> Option<String> {
     // On FreeBSD we can short-circuit and avoid parsing SMBIOS
-    #[cfg(target_os = "freebsd")]
+    #[cfg(any(target_os = "freebsd", target_os = "dragonfly"))]
     if let Ok(product) = kenv_get("smbios.system.product") {
         return Some(product);
     }
@@ -226,7 +226,7 @@
     platform
 }
 
-#[cfg(target_os = "freebsd")]
+#[cfg(any(target_os = "freebsd", target_os = "dragonfly"))]
 pub fn get_smbios() -> Option<SmbiosStore> {
     trace!("get_smbios() FreeBSD entry");
     // Get the SMBIOS entrypoint address from the kernel environment
@@ -314,7 +314,7 @@
     SmbiosStore::from_table_data(table_data, major, minor)
 }
 
-#[cfg(target_os = "freebsd")]
+#[cfg(any(target_os = "freebsd", target_os = "dragonfly"))]
 fn kenv_get(name: &str) -> nix::Result<String> {
     use libc::{c_int, KENV_GET, KENV_MVALLEN};
     use nix::errno::Errno;
