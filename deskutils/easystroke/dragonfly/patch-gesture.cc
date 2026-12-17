--- gesture.cc.orig
+++ gesture.cc
@@ -141,3 +141,9 @@
 	}
 	return Stroke::create(s, 0, 0, AnyModifier, false);
 }
+
+#ifdef __DragonFly__
+// Nothing else instantiates these for the text archives with gcc 12.
+template void Stroke::save(boost::archive::text_oarchive &, const unsigned int) const;
+template void Stroke::load(boost::archive::text_iarchive &, const unsigned int);
+#endif
