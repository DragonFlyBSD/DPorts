--- extensions/common/value_counter.cc.orig
+++ extensions/common/value_counter.cc
@@ -31,6 +31,12 @@
 ValueCounter::~ValueCounter() {
 }
 
+#if defined(__DragonFly__)
+size_t ValueCounter::distinct_count() const {
+  return entries_.size();
+}
+#endif
+
 bool ValueCounter::Add(const base::Value& value) {
   ++total_count_;
   for (auto& entry : entries_) {
