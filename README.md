# SCCI-CORE — Passe 8

[![DOI](https://zenodo.org/badge/DOI/10.5281/zenodo.24702436.svg)](https://doi.org/10.5281/zenodo.24702436)

Bornes IEEE 754 et runs WP enforce_gauge/diffusion (Frama-C 33 / WP /
Alt-Ergo 2.4.2 et 2.6.5 / Gappa 1.4.1).

## Résultats
- Lemmes IEEE 754 : 2/6 prouvés (Alt-Ergo 2.6.5), 4 axiomes explicites ;
  variantes A-D sans gain, cause probable non démontrée.
- enforce_gauge : 19/20 (timeout sur ensures_gauge, inchangé).
- diffusion implicit_diffusion_cg_aniso : 36/96 (35 Qed, 1 Alt-Ergo
  2.4.2, 60 timeouts).

## Intégrité
Voir pass8/SHA256SUMS.txt (11 fichiers couverts).

## Antécédent
Passe 7 v2 : DOI 10.5281/zenodo.24646815 (toutes versions :
10.5281/zenodo.24622514).

## DOI de la Passe 8
Version v1 : 10.5281/zenodo.24702436 (toutes versions :
10.5281/zenodo.24702435).