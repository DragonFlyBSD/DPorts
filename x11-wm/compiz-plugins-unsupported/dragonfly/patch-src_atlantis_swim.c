--- src/atlantis/swim.c.orig
+++ src/atlantis/swim.c
@@ -411,6 +411,8 @@
 
     float psi = as->fish[i].psi;
     float theta = as->fish[i].theta;
+
+    int type = as->fish[i].type;
 
     float factor = 5+5*fabs(symmDistr());
     float randPsi = 10*symmDistr();
@@ -475,15 +477,15 @@
 	    factor = 1; /* positive means form group, negative means stay away.
 			   the amount is proportional to the relative
 			   importance of the pairs of fish.*/
-	    if (time < as->fish[j].type)
+	    if (type < as->fish[j].type)
 	    {
 		if (as->fish[j].type <= FISH2)
 		    factor =-1; /* fish is coming up against different fish */
 		else
-		    factor = *(float*) (time - as->fish[j].type) * 3;
+		    factor = (float) (type - as->fish[j].type) * 3;
 		    /* fish is coming against a shark, etc. */
 	    }
-	    else if (time == as->fish[j].type)
+	    else if (type == as->fish[j].type)
 	    {
 		if (as->fish[i].group != as->fish[j].group &&
 		    !atlantisGetSchoolSimilarGroups(s))
@@ -495,11 +497,11 @@
 
 	    if (atlantisGetSchoolSimilarGroups(s))
 	    {
-		if ( (time == CHROMIS  && (as->fish[j].type == CHROMIS2 ||
+		if ( (type == CHROMIS  && (as->fish[j].type == CHROMIS2 ||
 					   as->fish[j].type == CHROMIS3)) ||
-		     (time == CHROMIS2 && (as->fish[j].type == CHROMIS  ||
+		     (type == CHROMIS2 && (as->fish[j].type == CHROMIS  ||
 					   as->fish[j].type == CHROMIS3)) ||
-		     (time == CHROMIS3 && (as->fish[j].type == CHROMIS  ||
+		     (type == CHROMIS3 && (as->fish[j].type == CHROMIS  ||
 					   as->fish[j].type == CHROMIS2)))
 		    factor = 1;
 	    }
