
---

## Clôture de la passe 10 (2026-12-03)

### Bilan enforce_gauge (Frama-C 33.0 Arsenic, WP + RTE, z3 4.8.12 + Alt-Ergo 2.6.2, timeout 180 s)

**Plateau final : 57/59 buts prouvés** (run19.log, commit 530c1b9), contre 21/24 en passe 9.

- Deux anciens timeouts de la passe 9 (`loop_invariant_2_preserved`, `loop_invariant_4_preserved`) : **prouvés**
  après restructuration (invariant de somme partielle `sum_at(\at(phi,Pre), i)`, asserts d'arrondi FP élément par élément).
- **Nouvelle propriété `gauge_elements` prouvée** : chaque élément est corrigé de la moyenne exacte
  `sum_at(\at(phi,Pre), N*N) / (N*N)` à `1e-9` près — garantie absente de la passe 9.
- Tous les RTE prouvés (débordement `N <= 46340`, finitudes des accumulations).
- Méthode : décomposition de chaque obligation en maillons mono-difficulté (FP pur / anneau réel / triangulation),
  chaque maillon étant à la portée d'Alt-Ergo ou Z3 ; 11 runs itératifs (run9 -> run19).

### Feuilles Coq restantes (2)

1. `ensures_gauge` : `\abs(sum_at(phi, N*N)) <= 1e-9 * (N*N > 1 ? N*N : 1)` — forme somme ;
   tous les lemmes intermédiaires (somme partielle, arrondis, lien moyenne/somme) sont prouvés par WP,
   la preuve Coq n'a qu'à les réassembler.
2. `assert_13` : inégalité triangulaire `\abs(u+v) <= \abs(u)+\abs(v)` instanciée sur l'identité d'anneau
   déjà prouvée (`assert_12`) et les bornes prouvées (`3e-10`, `5e-10`) ; conséquence directe de
   `Rabs.Rabs_triangle` / `Ring`.

### Incidents et enseignements

- Édition par heredocs/sed dans Termux : deux corruptions de bloc (annotation orpheline, suppression
  collatérale de 42 lignes incluant `laplacian`). Restauration par md5 depuis `pass9/imex_mac_v3.c.bak_pass9_final`
  (bloc `laplacian` md5 `e067fb8f9c71928f2bd0b446da7761ff`, identique dans les 3 copies v3).
  **Enseignement** : commit Git immédiat après chaque run valide (appliqué à partir de `bce5834`).
- État final sauvegardé : `imex_mac_v4.c.bak_run19`, logs `run17.log`/`run18.log`/`run19.log`.

### Intégrité de l'archive passe 10
- Fichier : `scci_core_pass10.tar.gz`
- SHA-256 : `3ff762d2a4a0c656dd02115be3d3f556d7b1931a9c2cd14a3f80d6cc0f23323b`
- Commit de référence : `56c65d8` (ancêtrité validée : `530c1b9` dans l'historique poussé)

### DOI Zenodo passe 10
- Dépôt : SCCI-CORE — Passe 10 (v3 du concept 10.5281/zenodo.24702435)
- DOI de version : 10.5281/zenodo.24770332
- Publié : 2026-12-03 ; md5 fichier déposé : 913c3a0bd34240e4ccab696b2434b597
- Chaîne complète : Termux (run19, commit 530c1b9) → GitHub release pass10-archive
  (commit 56c65d8, SHA-256 3ff762d2...) → Zenodo v3 (10.5281/zenodo.24770332)
- Passe 10 close. Travail restant : réassemblage Coq des deux feuilles
  (coq_ensures_gauge.v, coq_assert_13.v) hors session Termux.
