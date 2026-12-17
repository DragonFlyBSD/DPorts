--- framework_lib/src/esrt/mod.rs.orig
+++ framework_lib/src/esrt/mod.rs
@@ -502,6 +502,12 @@
 }
 #[cfg(target_os = "freebsd")]
 ioctl_readwrite!(efi_get_table, b'E', 1, EfiGetTableIoc);
+
+// DragonFly: EFIIOC_GET_TABLE returns a kernel address, not the table.
+#[cfg(all(not(feature = "uefi"), target_os = "dragonfly"))]
+pub fn get_esrt() -> Option<Esrt> {
+    None
+}
 
 #[cfg(all(not(feature = "uefi"), target_os = "freebsd"))]
 pub fn get_esrt() -> Option<Esrt> {
