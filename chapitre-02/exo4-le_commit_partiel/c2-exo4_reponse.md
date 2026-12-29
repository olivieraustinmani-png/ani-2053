git add -p : oui au premier bloc, non au second. Premier diff indexé :
diff --git a/document.txt b/document.txt
index 0507bf4..a0912a3 100644
--- a/document.txt
+++ b/document.txt
@@ -1,5 +1,5 @@
 Ligne 1 : base
-Ligne 2 : base
+Ligne 2 : titre revise
 Ligne 3 : base
 Ligne 4 : base
 Ligne 5 : base
Deuxième diff indexé après git add : 
diff --git a/document.txt b/document.txt
index a0912a3..88caa23 100644
--- a/document.txt
+++ b/document.txt
@@ -26,7 +26,7 @@ Ligne 25 : base
 Ligne 26 : base
 Ligne 27 : base
 Ligne 28 : base
-Ligne 29 : base
+Ligne 29 : contenu revise
 Ligne 30 : base
 Ligne 31 : base
 Ligne 32 : base
000d960 Revise le contenu
fb55060 Revise le titre
