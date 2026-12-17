--- F77.pm.orig
+++ F77.pm
@@ -334,7 +334,7 @@
 
 ### FreeBSD ###
 
-if($^O =~ /Freebsd/i) {
+if($^O =~ /(Freebsd|Dragonfly)/i) {
   $gfortran = 'FB_GFORTRAN';
   $fallback_compiler = 'G77';
 }
@@ -388,6 +388,7 @@
 
    $system   = ucfirst $Config{'osname'} unless $system;
    $system = 'Cygwin' if $system =~ /Cygwin/;
+   $system = 'Freebsd' if $system =~ /Dragonfly/;
    $compiler = get $F77config{$system}{DEFAULT} unless $compiler;
 
    debug "$Pkg: Using system=$system compiler=" .
