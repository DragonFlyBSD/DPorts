--- cargo-crates/openssl-src-300.3.1+3.3.1/src/lib.rs.orig
+++ cargo-crates/openssl-src-300.3.1+3.3.1/src/lib.rs
@@ -236,6 +236,9 @@
             // `__imp_CertOpenStore` when building the capieng engine.
             // Let's disable just capieng.
             configure.arg("no-capieng");
+        } else if target.contains("dragonfly") {
+            // No crypto/cryptodev.h on DragonFly.
+            configure.arg("no-devcryptoeng");
         }
 
         if target.contains("musl") {
