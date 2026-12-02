# RESERVE_fp_model.md - Pass 8

Les six lemmes de ieee754_bounds.h sont des AXIOMES tant qu'ils ne
sont pas decharges par Gappa 1.4.1 (via Why3) ou Coq.

Constantes : IEEE754_EPS = 2^-53, IEEE754_ETA = 2^-1075.

Simplification : le terme +ETA dans add/sub est valide mais lache
(erreur reelle souvent nulle pour un resultat sous-normal pur).

Validation independante (H. Daye) : adequation des lemmes a
l'objectif, pas une preuve.

## Ajustement du 30/11/2026

- IEEE754_EPS est defini exactement comme 1.0/9007199254740992.0 (= 2^-53).
- IEEE754_ETA est une approximation decimale PAR EXCES de 2^-1075
  (2.4703282292062328e-324 >= 2^-1075). Les axiomes restent valides ;
  ils sont marginalement plus faibles que la formulation exacte.
- Syntaxe prouveur : -wp-prover gappa (sans prefixe why3:), Frama-C 33.

## Variantes A-D (30/11/2026)

Aucune amelioration ; formulation originale conservee. Cause probable (non demontree) :
arithmetique non lineaire intrinseque. Voir logs/PREUVE_EFFORT.md.

## Runs WP enforce_gauge et diffusion (30/11/2026)

- enforce_gauge : 19/20 buts prouves (Alt-Ergo 2.4.2). Timeout sur
  ensures_gauge, resultat inchangé par rapport a la Passe 7.
- diffusion implicit_diffusion_cg_aniso : 36/96 buts prouves
  (35 Qed, 1 Alt-Ergo 2.4.2, 60 Timeout). Journal complet archive
  dans logs/pass8_diffusion.log (md5 0b2cf31b52e66e4cee5b2169afb98f72).
- Remarque : ces runs utilisent Alt-Ergo 2.4.2 ; les runs de lemmes
  IEEE 754 (voir logs/PREUVE_EFFORT.md) ont utilise Alt-Ergo 2.6.5.
---

## Clôture passe 9 — campagne `enforce_gauge` (essais 1–15, 01/12/2026)

### Résultat final

**21 / 24 buts prouvés** (`pass9/essai15_t600.log`, MD5 `2c78b240d1ce62d99170a1709dad2309`),
contre **19/20** en baseline pass8 (`logs/pass8_enforce_gauge.log`, Alt-Ergo 2.4.2 seul).
Outils : Frama-C 33 (Arsenic), WP modèle `typed+ref` ; Alt-Ergo 2.6.2, Gappa 1.4.1, Z3 4.8.12.

Buts restants en timeout (3) : `ensures_gauge`, `loop_invariant_2_preserved`,
`loop_invariant_4_preserved`.

### Journal des essais (MD5 vérifiés)

| Essai | Modification | Résultat | MD5 du log |
|---|---|---|---|
| Essai 1 | lemme `sum_at_split` | — | `d0f1cb0de525150a94a8c1b37470f168` |
| Essai 2 | Gappa + split | — | `a025de764750388aba656697eab52e9c` |
| Essai 3 | invariant renforcé | — | `df542728e7fb036a814339b71b1b9a7a` |
| Essai 4 | invariants `\at(phi,Pre)` corrigés | 20/24 (4 timeouts) | `9597e6c2445a1c8ebdeac68eb8af7e4e` |
| Essai 5 | combine | 20/24 | `4351eb206278cbd36754fec4426cce71` |
| Essai 6 | Kahan + fantômes `real` | échec parsing : Frama-C 33 refuse les fantômes de type logique | `231bf9cc7a4b8d12b2b8a2a9523e73da` |
| Essai 7 | `-wp-model float+ref` | modèle ignoré silencieusement, 20/24 | `9fdeb6d20d858dc424ae7df8de898b02` |
| Essai 8 | invariants `\exact` (boucle 1) | `\exact` non défini, 20/26 | `32f7641c3db6d5469ec135a48568cbd3` |
| Essai 9 | `-wp-model typed+ref+float` | modèle appliqué, `\exact` toujours non défini, 20/26 | `d90f0db932906629390552a0100516e2` |
| **Essai 10** | **Z3 ajouté (`-wp-prover z3,gappa,alt-ergo`)** | **21/24 — `loop_invariant_2_established` déchargé par Z3 (168 ms)** | `7910975a2e45910931463bc173d4302d` |
| Essai 11 | Z3 en tête, 180 s | 21/24 | `9e25b7030ebee8883b55a1423f501a6f` |
| Essai 12 | `z3@noBV` | prouveur inconnu de why3, abandon | `cc4f7a660ecf887bf43daca590371a1d` |
| Essai 13 | assertion `\abs(s*(double)total - sum_at(...))` | assertion elle-même en timeout, 21/25 | `89291a74d44c67ecf1946eced3559b04` |
| Essai 14 | modèle `typed+ref+nat` | 21/24, mêmes 3 timeouts | `cacbc252c99203520b5e855e1e1fcb79` |
| Essai 15 | timeout 300 s | 21/24 — plateau définitif | `2c78b240d1ce62d99170a1709dad2309` |

Logs de baseline pass9 : `baseline_pass9.log` (`dc50793a6ff689f249b16d9e45456fee`),
`baseline_gauge_t60.log` (`f93bc0960598a1928c7a6334891fe142`),
`baseline_gauge_norte_t60.log` (`aa52da859c1d6cd03f2d44ac9fd4cb1d`).

### Obstacle caractérisé

Les 3 buts restants mélangent deux univers que les prouveurs disponibles ne
traitent pas simultanément : l'arrondi flottant IEEE 754 (domaine de Gappa) et
l'algèbre exacte sur `sum_at` (domaine SMT), plus le produit non linéaire
`total * s` avec conversion `int -> double` dans `ensures_gauge`. Les
invariants sont mathématiquement valides (erreur cumulée ~6.9e-10 * total,
facteur ~1,45 sous la borne du contrat) ; le blocage est purement
déductionnel, pas sémantique.

### Pistes éliminées (par essai documenté)

1. Variantes A–D (pass8) : aucune amélioration ;
2. Sommation de Kahan + variables fantômes de type logique : Frama-C 33
   n'implémente pas les fantômes `real` (essai 6) ;
3. Modèle `float` : `float+ref` silencieusement ignoré ; `typed+ref+float`
   appliqué mais builtin `\exact` non défini dans cette installation
   (essais 7–9) ;
4. Assertion intermédiaire `s * (double)total` : produit non linéaire hors de
   portée de Z3 à 180 s (essai 13) ;
5. Modèle `+nat` : aucun effet (essai 14) ;
6. Budgets 60 → 300 s : aucun effet (essais 10–15).

### Progrès établi

Z3 4.8.12 décharge `loop_invariant_2_established` en 168 ms (essai 10) :
les timeouts d'Alt-Ergo 2.4.2 provenaient de la capacité du prouveur sur le
mélange arrondi/algèbre, et non d'une impossibilité structurelle.

### Travail futur : décharge Coq interactive des 3 buts

Prérequis : installer Coq dans le proot (`apt install coq`), vérifier
`why3 config detect`, générer les obligations avec `-wp-prover coq`
(un fichier `.v` par but). Stratégie par but : (1) réécriture algébrique de
`sum_at` via `sum_at_split` ; (2) isolation du terme d'arrondi
`d := s' - (s + phi[i])`, borné par `2^-53 * |s + phi[i]|` par la théorie
flottante de WP ; (3) majoration via les gardes RTE ; (4) conclusion par
`lra`. Pour `ensures_gauge`, établir d'abord interactivement le lemme
auxiliaire `|s*(double)total - sum_at(\at(phi,Pre), total)| <= 4.6e-10*total
+ 2.3e-10`, puis combiner par algèbre pure. Effort estimé : ~1 session pour
`loop_invariant_2_preserved`, 1–2 pour `loop_invariant_4_preserved`, 2–3
pour `ensures_gauge`. Plan B : axiomatiser l'arrondi en lemmes ACSL validés
séparément par Gappa sur des buts mono-opération.

### État figé

- `pass9/imex_mac_v3.c` : état final MD5 `a6404d215d0ca0cef645b035c4e6b8f9`
  (= `bak_essai4` = `bak_pass9_final`) ; état initial `87515eab62f96b304939ea2128c59c83`
  (= `bak_baseline` = `bak_essai2`) ;
- Commit d'archivage : `8dd318c` (23 fichiers, branche `pass9`),
  tag `pass9-archive`.

---

## Clôture passe 9 — campagne `enforce_gauge` (essais 1–15, 01/12/2026)

### Résultat final

**21 / 24 buts prouvés** (`pass9/essai15_t600.log`, MD5 `2c78b240d1ce62d99170a1709dad2309`),
contre **19/20** en baseline pass8 (`logs/pass8_enforce_gauge.log`, Alt-Ergo 2.4.2 seul).
Outils : Frama-C 33 (Arsenic), WP modèle `typed+ref` ; Alt-Ergo 2.6.2, Gappa 1.4.1, Z3 4.8.12.

Buts restants en timeout (3) : `ensures_gauge`, `loop_invariant_2_preserved`,
`loop_invariant_4_preserved`.

### Journal des essais (MD5 vérifiés)

| Essai | Modification | Résultat | MD5 du log |
|---|---|---|---|
| Essai 1 | lemme `sum_at_split` | — | `d0f1cb0de525150a94a8c1b37470f168` |
| Essai 2 | Gappa + split | — | `a025de764750388aba656697eab52e9c` |
| Essai 3 | invariant renforcé | — | `df542728e7fb036a814339b71b1b9a7a` |
| Essai 4 | invariants `\at(phi,Pre)` corrigés | 20/24 (4 timeouts) | `9597e6c2445a1c8ebdeac68eb8af7e4e` |
| Essai 5 | combine | 20/24 | `4351eb206278cbd36754fec4426cce71` |
| Essai 6 | Kahan + fantômes `real` | échec parsing : Frama-C 33 refuse les fantômes de type logique | `231bf9cc7a4b8d12b2b8a2a9523e73da` |
| Essai 7 | `-wp-model float+ref` | modèle ignoré silencieusement, 20/24 | `9fdeb6d20d858dc424ae7df8de898b02` |
| Essai 8 | invariants `\exact` (boucle 1) | `\exact` non défini, 20/26 | `32f7641c3db6d5469ec135a48568cbd3` |
| Essai 9 | `-wp-model typed+ref+float` | modèle appliqué, `\exact` toujours non défini, 20/26 | `d90f0db932906629390552a0100516e2` |
| **Essai 10** | **Z3 ajouté (`-wp-prover z3,gappa,alt-ergo`)** | **21/24 — `loop_invariant_2_established` déchargé par Z3 (168 ms)** | `7910975a2e45910931463bc173d4302d` |
| Essai 11 | Z3 en tête, 180 s | 21/24 | `9e25b7030ebee8883b55a1423f501a6f` |
| Essai 12 | `z3@noBV` | prouveur inconnu de why3, abandon | `cc4f7a660ecf887bf43daca590371a1d` |
| Essai 13 | assertion `\abs(s*(double)total - sum_at(...))` | assertion elle-même en timeout, 21/25 | `89291a74d44c67ecf1946eced3559b04` |
| Essai 14 | modèle `typed+ref+nat` | 21/24, mêmes 3 timeouts | `cacbc252c99203520b5e855e1e1fcb79` |
| Essai 15 | timeout 300 s | 21/24 — plateau définitif | `2c78b240d1ce62d99170a1709dad2309` |

Logs de baseline pass9 : `baseline_pass9.log` (`dc50793a6ff689f249b16d9e45456fee`),
`baseline_gauge_t60.log` (`f93bc0960598a1928c7a6334891fe142`),
`baseline_gauge_norte_t60.log` (`aa52da859c1d6cd03f2d44ac9fd4cb1d`).

### Obstacle caractérisé

Les 3 buts restants mélangent deux univers que les prouveurs disponibles ne
traitent pas simultanément : l'arrondi flottant IEEE 754 (domaine de Gappa) et
l'algèbre exacte sur `sum_at` (domaine SMT), plus le produit non linéaire
`total * s` avec conversion `int -> double` dans `ensures_gauge`. Les
invariants sont mathématiquement valides (erreur cumulée ~6.9e-10 * total,
facteur ~1,45 sous la borne du contrat) ; le blocage est purement
déductionnel, pas sémantique.

### Pistes éliminées (par essai documenté)

1. Variantes A–D (pass8) : aucune amélioration ;
2. Sommation de Kahan + variables fantômes de type logique : Frama-C 33
   n'implémente pas les fantômes `real` (essai 6) ;
3. Modèle `float` : `float+ref` silencieusement ignoré ; `typed+ref+float`
   appliqué mais builtin `\exact` non défini dans cette installation
   (essais 7–9) ;
4. Assertion intermédiaire `s * (double)total` : produit non linéaire hors de
   portée de Z3 à 180 s (essai 13) ;
5. Modèle `+nat` : aucun effet (essai 14) ;
6. Budgets 60 → 300 s : aucun effet (essais 10–15).

### Progrès établi

Z3 4.8.12 décharge `loop_invariant_2_established` en 168 ms (essai 10) :
les timeouts d'Alt-Ergo 2.4.2 provenaient de la capacité du prouveur sur le
mélange arrondi/algèbre, et non d'une impossibilité structurelle.

### Travail futur : décharge Coq interactive des 3 buts

Prérequis : installer Coq dans le proot (`apt install coq`), vérifier
`why3 config detect`, générer les obligations avec `-wp-prover coq`
(un fichier `.v` par but). Stratégie par but : (1) réécriture algébrique de
`sum_at` via `sum_at_split` ; (2) isolation du terme d'arrondi
`d := s' - (s + phi[i])`, borné par `2^-53 * |s + phi[i]|` par la théorie
flottante de WP ; (3) majoration via les gardes RTE ; (4) conclusion par
`lra`. Pour `ensures_gauge`, établir d'abord interactivement le lemme
auxiliaire `|s*(double)total - sum_at(\at(phi,Pre), total)| <= 4.6e-10*total
+ 2.3e-10`, puis combiner par algèbre pure. Effort estimé : ~1 session pour
`loop_invariant_2_preserved`, 1–2 pour `loop_invariant_4_preserved`, 2–3
pour `ensures_gauge`. Plan B : axiomatiser l'arrondi en lemmes ACSL validés
séparément par Gappa sur des buts mono-opération.

### État figé

- `pass9/imex_mac_v3.c` : état final MD5 `a6404d215d0ca0cef645b035c4e6b8f9`
  (= `bak_essai4` = `bak_pass9_final`) ; état initial `87515eab62f96b304939ea2128c59c83`
  (= `bak_baseline` = `bak_essai2`) ;
- Commit d'archivage : `8dd318c` (23 fichiers, branche `pass9`),
  tag `pass9-archive`.

DOI Zenodo de la Passe 9 : 10.5281/zenodo.24734004
(DOI toutes versions du dépôt SCCI-CORE : 10.5281/zenodo.24702435 ;
version précédente — Passe 8 v1 : 10.5281/zenodo.24702436).
Archive source : release GitHub « pass9-archive » (commit 112be30),
SHA-256 de scci-core-pass8-pass9-archive.tar.gz :
7fb961ff773351f1e5f06472d26710665bddb1c93a6b4a5477ed7c45574978ee.
