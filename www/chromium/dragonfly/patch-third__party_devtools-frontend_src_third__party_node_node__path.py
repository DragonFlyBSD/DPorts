--- third_party/devtools-frontend/src/third_party/node/node_path.py.orig
+++ third_party/devtools-frontend/src/third_party/node/node_path.py
@@ -31,6 +31,7 @@
         'Linux': ('linux', 'node-linux-x64', 'bin', 'node'),
         'OpenBSD': ('openbsd', 'node-openbsd', 'bin', 'node'),
         'FreeBSD': ('freebsd', 'node-freebsd', 'bin', 'node'),
+        'DragonFly': ('dragonfly', 'node-dragonfly', 'bin', 'node'),
         'Windows': ('win', 'node.exe'),
     }[platform.system()]
     devtools_checkout_path = os.path.join(os.path.dirname(__file__), *relative)
