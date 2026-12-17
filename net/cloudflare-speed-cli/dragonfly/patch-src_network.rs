--- src/network.rs.orig
+++ src/network.rs
@@ -230,6 +230,25 @@
     None
 }
 
+#[cfg(target_os = "dragonfly")]
+fn get_default_interface(family: Option<IpFamily>) -> Option<String> {
+    // No netstat --libxo here; route(8) names the interface.
+    let mut args = vec!["-n", "get"];
+    if family == Some(IpFamily::V6) {
+        args.push("-inet6");
+    }
+    args.push("default");
+    let output = Command::new("/sbin/route").args(&args).output().ok()?;
+    if !output.status.success() {
+        return None;
+    }
+    let output_str = String::from_utf8(output.stdout).ok()?;
+    output_str
+        .lines()
+        .find_map(|line| line.trim().strip_prefix("interface: "))
+        .map(|iface| iface.trim().to_string())
+}
+
 #[cfg(target_os = "netbsd")]
 fn get_default_interface(family: Option<IpFamily>) -> Option<String> {
     let netstat_args: &[&str] = if family == Some(IpFamily::V6) {
@@ -383,7 +402,7 @@
     Some(is_wireless)
 }
 
-#[cfg(target_os = "netbsd")]
+#[cfg(any(target_os = "netbsd", target_os = "dragonfly"))]
 fn check_if_wireless(iface: &str) -> Option<bool> {
     if let Ok(output) = Command::new("ifconfig").arg(iface).output() {
         if output.status.success() {
@@ -478,7 +497,7 @@
     None
 }
 
-#[cfg(target_os = "freebsd")]
+#[cfg(any(target_os = "freebsd", target_os = "dragonfly"))]
 fn get_wireless_ssid(iface: &str) -> Option<String> {
     let output = Command::new("ifconfig").arg(iface).output().ok()?;
 
@@ -632,7 +651,7 @@
         .filter(|s| !s.is_empty())
 }
 
-#[cfg(any(target_os = "macos", target_os = "freebsd"))]
+#[cfg(any(target_os = "macos", target_os = "freebsd", target_os = "dragonfly"))]
 // The same code works both for macOS and FreeBSD
 fn get_interface_mac(iface: &str) -> Option<String> {
     // Use `ifconfig <iface>` and parse the `ether` line
