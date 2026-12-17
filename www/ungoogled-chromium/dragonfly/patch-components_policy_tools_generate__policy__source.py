--- components/policy/tools/generate_policy_source.py.orig
+++ components/policy/tools/generate_policy_source.py
@@ -36,9 +36,9 @@
   'ios': ['ios'],
   'fuchsia': ['fuchsia'],
   'chrome.win': ['win'],
-  'chrome.linux': ['linux', 'openbsd', 'freebsd'],
+  'chrome.linux': ['linux', 'openbsd', 'freebsd', 'dragonfly'],
   'chrome.mac': ['mac'],
-  'chrome.*': ['win', 'mac', 'linux', 'openbsd', 'freebsd'],
+  'chrome.*': ['win', 'mac', 'linux', 'openbsd', 'freebsd', 'dragonfly'],
   'chrome.win7': ['win'],
 }
 
