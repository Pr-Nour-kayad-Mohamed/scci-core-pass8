# SCCI-CORE — Passe 12 (étape 2g, dernière)
[![DOI](https://zenodo.org/badge/DOI/10.5281/zenodo.25292252.svg)](https://doi.org/10.5281/zenodo.25292252)

Contrat de filtre `gate_command`, tests de mutation et traces de mesure Frama-C/WP. Résultats limités aux fichiers et réglages de `pass12/` : ce n'est pas une vérification complète du noyau SCCI.

- V1 : 25/25 buts prouvés ; mutant sans `spectral < 0` : 23/24. V2 : 11/11 ; sept mutants avec buts non prouvés (trois à 8/10, quatre à 9/11).
- `@assigns` de `project` (Alt-Ergo 2.6.2, timeout 60 s, 10 000 pas) : 37/84 pour le fichier d'origine, 40/85 pour `pass12_test_loop474.c` ; exécution unique.
- Résumé : `pass12/PASS12_SUMMARY.md`
- SHA-256 de l'archive v2 : `616762e00a06ef6693c1c98ead703398c23bd36cc9d852304a59cfbe485ebc18`
- DOI v7 : [10.5281/zenodo.25292252](https://doi.org/10.5281/zenodo.25292252) (toutes versions : 10.5281/zenodo.24702435)

---

# SCCI-CORE — Passe 11

[![DOI](https://zenodo.org/badge/DOI/10.5281/zenodo.24851893.svg)](https://doi.org/10.5281/zenodo.24851893)

`implicit_diffusion_cg_aniso` : **165/188 buts WP prouvés** (Frama-C 33.0, Alt-Ergo 2.6.2, timeout 60 s). Baseline : 51/146.
**23 buts résiduels non prouvés**, tous de finitude flottante (absence de débordement non démontrée) : cette passe n'est pas une vérification complète de la fonction.

- Tag : `pass11-final-r2` (remplace `pass11-final`) — résumé : `pass11/PASS11_SUMMARY.md`
- Release : https://github.com/Pr-Nour-kayad-Mohamed/scci-core-pass8/releases/tag/pass11-final-r2
- DOI v6 : 10.5281/zenodo.24851893 (toutes versions : 10.5281/zenodo.24702435)
- SHA-256 de l'archive : `9258c465d547d30b31e3e1d1ab26debe193c79105a8c183ce4ff1d8938c9e751`

---

# SCCI-CORE — Passe 10

[![DOI](https://zenodo.org/badge/DOI/10.5281/zenodo.24770332.svg)](https://doi.org/10.5281/zenodo.24770332)

Plateau WP 57/59 sur enforce_gauge, gauge_elements prouvée (Frama-C 33.0
Arsenic / WP / Z3 4.8.12 / Alt-Ergo 2.6.2, timeout 180 s).

## Résultats
- enforce_gauge : 57/59 buts prouvés (contre 21/24 en passe 9) ;
  les deux timeouts de la passe 9 sont prouvés après restructuration.
- Nouvelle propriété gauge_elements prouvée : chaque élément corrigé de
  la moyenne exacte à 1e-9 près.
- Tous les RTE prouvés (débordement N <= 46340, finitudes).
- 2 feuilles Coq restantes (ensures_gauge, assert_13), squelettes fournis
  dans pass10/coq_*.v.

## Intégrité
Voir scci_core_pass10/SHA256SUMS.txt (9 fichiers couverts).
SHA-256 archive : 3ff762d2a4a0c656dd02115be3d3f556d7b1931a9c2cd14a3f80d6cc0f23323b

## Antécédent
Passe 9 v2 : DOI 10.5281/zenodo.24734004 (toutes versions :
10.5281/zenodo.24702435).

## DOI de la Passe 10
Version v3 : 10.5281/zenodo.24770332 (toutes versions :
10.5281/zenodo.24702435).

Release : https://github.com/Pr-Nour-kayad-Mohamed/scci-core-pass8/releases/tag/pass10-archive
