--- src/libs/zbxsysinfo/freebsd/diskspace.c.orig
+++ src/libs/zbxsysinfo/freebsd/diskspace.c
@@ -36,7 +36,9 @@
 	{MNT_QUOTA,		"with quotas"},
 	{MNT_RDONLY,		"read-only"},
 	{MNT_SYNCHRONOUS,	"synchronous"},
+#if defined(MNT_UNION)
 	{MNT_UNION,		"union"},
+#endif
 	{MNT_NOCLUSTERR,	"noclusterr"},
 	{MNT_NOCLUSTERW,	"noclusterw"},
 	{MNT_SUIDDIR,		"suiddir"},
@@ -44,8 +46,12 @@
 #if defined(MNT_SUJ)
 	{MNT_SUJ,		"journaled soft-updates"},
 #endif
+#if defined(MNT_MULTILABEL)
 	{MNT_MULTILABEL,	"multilabel"},
+#endif
+#if defined(MNT_ACLS)
 	{MNT_ACLS,		"acls"},
+#endif
 #if defined(MNT_NFS4ACLS)
 	{MNT_NFS4ACLS,		"nfsv4acls"},
 #endif
