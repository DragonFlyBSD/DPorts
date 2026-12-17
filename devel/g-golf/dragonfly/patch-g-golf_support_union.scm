--- g-golf/support/union.scm.orig
+++ g-golf/support/union.scm
@@ -68,14 +68,59 @@
           !discriminator)
 
 
+;; Guile 3.0.11 dropped (system foreign)'s *readers* and *writers* and
+;; made align a macro; these are g-golf 0.8.7's own definitions.
+(define (writer-complex set size)
+  (lambda (bv i val)
+    (set bv i (real-part val))
+    (set bv (+ i size) (imag-part val))))
+
+(define (reader-complex ref size)
+  (lambda (bv i)
+    (make-rectangular
+     (ref bv i)
+     (ref bv (+ i size)))))
+
 (define %readers
-  (@@ (system foreign) *readers*))
+  `((,float . ,bytevector-ieee-single-native-ref)
+    (,double . ,bytevector-ieee-double-native-ref)
+    ,@(if (defined? 'complex-float)
+          `((,complex-float
+             . ,(reader-complex bytevector-ieee-single-native-ref (sizeof float)))
+            (,complex-double
+             . ,(reader-complex bytevector-ieee-double-native-ref (sizeof double))))
+          '())
+    (,int8 . ,bytevector-s8-ref)
+    (,uint8 . ,bytevector-u8-ref)
+    (,int16 . ,bytevector-s16-native-ref)
+    (,uint16 . ,bytevector-u16-native-ref)
+    (,int32 . ,bytevector-s32-native-ref)
+    (,uint32 . ,bytevector-u32-native-ref)
+    (,int64 . ,bytevector-s64-native-ref)
+    (,uint64 . ,bytevector-u64-native-ref)
+    (* . ,(@@ (system foreign) bytevector-pointer-ref))))
 
 (define %writers
-  (@@ (system foreign) *writers*))
+  `((,float . ,bytevector-ieee-single-native-set!)
+    (,double . ,bytevector-ieee-double-native-set!)
+    ,@(if (defined? 'complex-float)
+          `((,complex-float
+             . ,(writer-complex bytevector-ieee-single-native-set! (sizeof float)))
+            (,complex-double
+             . ,(writer-complex bytevector-ieee-double-native-set! (sizeof double))))
+          '())
+    (,int8 . ,bytevector-s8-set!)
+    (,uint8 . ,bytevector-u8-set!)
+    (,int16 . ,bytevector-s16-native-set!)
+    (,uint16 . ,bytevector-u16-native-set!)
+    (,int32 . ,bytevector-s32-native-set!)
+    (,uint32 . ,bytevector-u32-native-set!)
+    (,int64 . ,bytevector-s64-native-set!)
+    (,uint64 . ,bytevector-u64-native-set!)
+    (* . ,(@@ (system foreign) bytevector-pointer-set!))))
 
-(define %align
-  (@@ (system foreign) align))
+(define (%align off alignment)
+  (1+ (logior (1- off) (1- alignment))))
 
 (define* (make-c-union types #:optional (type #f) (val #f))
   (let* ((size (apply max (map sizeof types)))
