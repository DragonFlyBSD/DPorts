--- lib/queue.h.orig
+++ lib/queue.h
@@ -63,6 +63,22 @@
 #include "freebsd-queue.h"
 #endif /* defined(__OpenBSD__) && !defined(STAILQ_HEAD) */
 
+#ifdef __DragonFly__
+/* sys/queue.h may win the guard; it names these _FOREACH_MUTABLE. */
+#ifndef SLIST_FOREACH_SAFE
+#define SLIST_FOREACH_SAFE SLIST_FOREACH_MUTABLE
+#endif
+#ifndef STAILQ_FOREACH_SAFE
+#define STAILQ_FOREACH_SAFE STAILQ_FOREACH_MUTABLE
+#endif
+#ifndef LIST_FOREACH_SAFE
+#define LIST_FOREACH_SAFE LIST_FOREACH_MUTABLE
+#endif
+#ifndef TAILQ_FOREACH_SAFE
+#define TAILQ_FOREACH_SAFE TAILQ_FOREACH_MUTABLE
+#endif
+#endif
+
 #ifndef TAILQ_POP_FIRST
 #define TAILQ_POP_FIRST(head, field)                                           \
 	({  typeof((head)->tqh_first) _elm = TAILQ_FIRST(head);                \
