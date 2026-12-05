# Passe 11 - implicit_diffusion_cg_aniso (pass11/imex_mac_v4_pass11.c)

Resultat final : 165 / 188 buts prouves (87,8 %) - Qed 128, Alt-Ergo 2.6.2 37, Timeout 23.
Code source mesure : commit 9d9c143. Log : pass11/wp_pass11_iter8.log.

Outils (Ubuntu proot) : Frama-C 33.0 (Arsenic), Z3 4.8.12, Alt-Ergo 2.6.2, Coq 8.18.0 / OCaml 4.14.1.
Commande :
frama-c -wp -wp-rte -wp-prover alt-ergo:2.6.2 -wp-timeout 60 -wp-fct implicit_diffusion_cg_aniso pass11/imex_mac_v4_pass11.c

## Trajectoire
| Etape | Commit | Buts | Prouves |
|---|---|---|---|
| Baseline (pass11/wp_pass11_baseline.log) | non verifie | 146 | 51 |
| Premier run WP reel apres iter2 (wp_pass11_iter2.log) | 78d27fc | 118 | 45 |
| Iter 3c | 9e318c7 | 178 | 126 |
| Iter 4 (memcpy -> boucle) | 0439b40 | 189 | 143 |
| Iter 5 (separation vs cg_*) | 11b4912 | 189 | 144 |
| Iter 6 (k dans loop assigns) | 00bd05c | 182 | 147 |
| Iter 7 (assigns contrat cg_*) | ebef246 | 182 | 157 |
| Iter 8 (rr, rr_new >= 0) | 9d9c143 | 188 | 165 |

## Modifications de code et de contrats
- Tableaux de travail cg_r, cg_p, cg_Ap, cg_Ax statiques (N <= CG_ANISO_MAX_N = 256).
- memcpy remplace par une boucle de copie annotee.
- Contrat de laplacian_aniso : separation et finitude des entrees.
- Contrat de implicit_diffusion_cg_aniso : assigns incluant cg_*, separation de x et out avec cg_*.

## Residuels (23 buts, tous de finitude flottante)
- 19 assert_rte_is_nan_or_infinite
- 2 call_laplacian_aniso_*_requires_3 (finitude de out et de p)
- 1 call_sqrt_requires_finite_arg, 1 call_fabs_requires_finite_arg
Cause : aucune borne de magnitude sur les entrees ; laplacian_aniso sans ensures ;
alpha = rr/pAp et beta = rr_new/rr non bornes. Hypothese non demontree : absence de debordement flottant.
Le chiffre initial 36/96 n'a jamais ete mesure et ne doit pas etre cite.
