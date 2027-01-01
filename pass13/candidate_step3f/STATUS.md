# Candidat step3f (laplacian_aniso + add_x, dbl_x, sub_d, mul_k, add_p, mul_w)
Mesure limitee a ces 7 fonctions, Alt-Ergo 2.6.2, -wp -wp-rte -wp-split. Ce n'est pas une verification complete du noyau SCCI.
- timeout 60 s : [wp] Proved goals:  696 / 720
- timeout 20 s : [wp] Proved goals:  691 / 720
- step3g (invariants sur x retires), 20 s : [wp] Proved goals:  675 / 711 -> regression, non retenu
Sous-buts non prouves a 60 s : 24 (assert_5, mem_access_4/5/6, call_add_x requires, loop_assigns_2, loop_invariant_5/6_preserved).
Le code C a ete modifie par rapport a step3b ; l'equivalence numerique n'est pas verifiee.
Versions : voir versions.txt. Execution unique par configuration.
