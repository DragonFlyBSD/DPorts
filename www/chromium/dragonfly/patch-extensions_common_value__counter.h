--- extensions/common/value_counter.h.orig
+++ extensions/common/value_counter.h
@@ -47,7 +47,12 @@
   size_t total_count() const { return total_count_; }
 
   // Returns the number of distinct values being counted.
+#if defined(__DragonFly__)
+  // Out of line: the libcxx dport's vector::size() needs a complete Entry.
+  size_t distinct_count() const;
+#else
   size_t distinct_count() const { return entries_.size(); }
+#endif
 
  private:
   struct Entry;
