--- src/elf.rs.orig
+++ src/elf.rs
@@ -20,11 +20,11 @@
 mod interp;
 #[cfg(target_os = "android")]
 mod ld_config_txt;
-#[cfg(target_os = "freebsd")]
+#[cfg(any(target_os = "freebsd", target_os = "dragonfly"))]
 mod ld_hints_freebsd;
 #[cfg(target_os = "openbsd")]
 mod ld_hints_openbsd;
-#[cfg(target_os = "freebsd")]
+#[cfg(any(target_os = "freebsd", target_os = "dragonfly"))]
 mod ld_libmap_freebsd;
 #[cfg(target_os = "linux")]
 mod ld_preload;
@@ -68,7 +68,7 @@
 
     interp: Option<String>,
     // Read by the glibc and the FreeBSD rules only.
-    #[cfg_attr(not(any(target_os = "linux", target_os = "freebsd")), allow(dead_code))]
+    #[cfg_attr(not(any(target_os = "linux", target_os = "freebsd", target_os = "dragonfly")), allow(dead_code))]
     soname: Option<String>,
     rpath: search_path::SearchPathVec,
     runpath: search_path::SearchPathVec,
@@ -555,7 +555,7 @@
 //   leak into the expansion.
 // - The NetBSD loader expands the token to the executable directory for
 //   every object, so the requesting object value is propagated.
-#[cfg(any(target_os = "freebsd", target_os = "openbsd"))]
+#[cfg(any(target_os = "freebsd", target_os = "dragonfly", target_os = "openbsd"))]
 fn origin_directory<P: AsRef<Path>>(filename: &P, _melc: Option<&ElfInfo>) -> String {
     let path = fs::canonicalize(filename).unwrap_or_else(|_| filename.as_ref().to_path_buf());
     path.parent()
@@ -577,7 +577,7 @@
 }
 #[cfg(all(
     target_family = "unix",
-    not(any(target_os = "freebsd", target_os = "openbsd", target_os = "netbsd"))
+    not(any(target_os = "freebsd", target_os = "dragonfly", target_os = "openbsd", target_os = "netbsd"))
 ))]
 fn origin_directory<P: AsRef<Path>>(filename: &P, _melc: Option<&ElfInfo>) -> String {
     filename
@@ -625,6 +625,10 @@
 #[cfg(target_os = "freebsd")]
 fn check_elf_header(elc: &ElfInfo) -> bool {
     elc.ei_osabi == ELFOSABI_FREEBSD
+}
+#[cfg(target_os = "dragonfly")]
+fn check_elf_header(elc: &ElfInfo) -> bool {
+    elc.ei_osabi == ELFOSABI_SYSV
 }
 #[cfg(target_os = "openbsd")]
 fn check_elf_header(elc: &ElfInfo) -> bool {
@@ -665,13 +669,13 @@
     system_dirs: search_path::SearchPathVec,
     platform: Option<&'a String>,
     all: bool,
-    #[cfg(target_os = "freebsd")]
+    #[cfg(any(target_os = "freebsd", target_os = "dragonfly"))]
     libmap: Option<ld_libmap_freebsd::LibMap>,
 }
 
 // Remap the dependency name using the libmap.conf mappings for the referencing
 // object path (FreeBSD only).
-#[cfg(target_os = "freebsd")]
+#[cfg(any(target_os = "freebsd", target_os = "dragonfly"))]
 fn libmap_dependency(config: &Config, refpath: &str, dependency: &String) -> String {
     match &config.libmap {
         Some(libmap) => libmap
@@ -681,7 +685,7 @@
         None => dependency.to_string(),
     }
 }
-#[cfg(all(target_family = "unix", not(target_os = "freebsd")))]
+#[cfg(all(target_family = "unix", not(any(target_os = "freebsd", target_os = "dragonfly"))))]
 fn libmap_dependency(_config: &Config, _refpath: &str, dependency: &String) -> String {
     dependency.to_string()
 }
@@ -981,7 +985,7 @@
         system_dirs,
         platform: platform.as_ref(),
         all,
-        #[cfg(target_os = "freebsd")]
+        #[cfg(any(target_os = "freebsd", target_os = "dragonfly"))]
         libmap: ld_libmap_freebsd::parse_libmap(&Path::new("/etc/libmap.conf")),
     };
 
@@ -1067,7 +1071,7 @@
         .ok();
     }
 }
-#[cfg(target_os = "freebsd")]
+#[cfg(any(target_os = "freebsd", target_os = "dragonfly"))]
 fn load_so_cache<P: AsRef<Path>>(ld_cache: &mut Option<LoaderCache>, _binary: &P, elc: &ElfInfo) {
     // The 32-bit compat objects use a separate hints file (the rtld
     // COMPAT_libcompat suffix), so the cache is reloaded for each binary.
@@ -1334,7 +1338,7 @@
 
         // The glibc and FreeBSD loaders also match a name against the main
         // object DT_SONAME.
-        #[cfg(any(target_os = "linux", target_os = "freebsd"))]
+        #[cfg(any(target_os = "linux", target_os = "freebsd", target_os = "dragonfly"))]
         if !elc.is_musl && parents[0].0.soname.as_deref() == Some(dependency.as_str()) {
             continue;
         }
@@ -1518,7 +1522,7 @@
             }
             #[cfg(target_os = "linux")]
             dep.elc.rpath.extend(elc.rpath.clone());
-            #[cfg(target_os = "freebsd")]
+            #[cfg(any(target_os = "freebsd", target_os = "dragonfly"))]
             if !dep.elc.has_runpath && parents[0].0.interp.is_some() {
                 dep.elc.rpath.extend(parents[0].0.rpath.clone());
             }
