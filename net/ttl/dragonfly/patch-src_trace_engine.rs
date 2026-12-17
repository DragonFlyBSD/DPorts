--- src/trace/engine.rs.orig
+++ src/trace/engine.rs
@@ -1229,7 +1229,7 @@
 
         // Set Don't Fragment flag (critical for PMTUD)
         if let Err(e) = set_dont_fragment(socket, self.target.is_ipv6()) {
-            let unsupported_ipv4_df = cfg!(target_os = "netbsd") && !self.target.is_ipv6();
+            let unsupported_ipv4_df = cfg!(any(target_os = "netbsd", target_os = "dragonfly")) && !self.target.is_ipv6();
             self.handle_pmtud_df_error(unsupported_ipv4_df, &e);
             return false;
         }
