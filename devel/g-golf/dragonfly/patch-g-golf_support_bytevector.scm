--- g-golf/support/bytevector.scm.orig
+++ g-golf/support/bytevector.scm
@@ -47,8 +47,9 @@
             list->ulongvector))
 
 
-(define %align
-  (@@ (system foreign) align))
+;; Guile 3.0.11 made (system foreign)'s align a macro.
+(define (%align off alignment)
+  (1+ (logior (1- off) (1- alignment))))
 
 (define %bv-ptr-ref
   (@@ (system foreign) bytevector-pointer-ref))
