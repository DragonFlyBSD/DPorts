--- cargo-crates/lua-src-547.0.0/src/lib.rs.orig
+++ cargo-crates/lua-src-547.0.0/src/lib.rs
@@ -85,7 +85,7 @@
             _ if target.contains("linux") => {
                 config.define("LUA_USE_LINUX", None);
             }
-            _ if target.ends_with("bsd") => {
+            _ if target.ends_with("bsd") || target.ends_with("dragonfly") => {
                 config.define("LUA_USE_LINUX", None);
             }
             _ if target.contains("apple-darwin") => {
