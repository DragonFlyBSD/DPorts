--- build/ninja_gen/src/archives.rs.orig
+++ build/ninja_gen/src/archives.rs
@@ -34,6 +34,7 @@
         let os = std::env::consts::OS;
         let arch = std::env::consts::ARCH;
         match (os, arch) {
+            ("dragonfly", "x86_64") => Self::LinuxX64,
             ("freebsd", "x86_64") => Self::LinuxX64,
             ("freebsd", "aarch64") => Self::LinuxArm,
             ("freebsd", "powerpc64") => Self::LinuxX64,
