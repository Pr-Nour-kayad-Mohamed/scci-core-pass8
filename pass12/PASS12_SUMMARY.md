# Passe 12, etape 2g - contrat de filtre gate_command (pass12/src)

Resultats limites aux fichiers, reglages et a l'environnement de pass12/. Ce n'est pas une verification formelle complete du noyau SCCI.

Outils (Ubuntu proot) : Frama-C, WP, Alt-Ergo 2.6.2.

## Resultats

| Objet | Buts prouves |
|---|---|
| V1 (gate_command, tool_bus_check) | 25 / 25 |
| V1, mutant sans spectral < 0 | 23 / 24 |
| V2 | 11 / 11 |
| V2, mutant M1 (logs/m1.log, 10 000 pas) | 8 / 10 |
| V2, sept mutants (10 000 et 1 000 000 de pas) | trois a 8/10, quatre a 9/11 |
| @assigns de project, fichier d'origine (logs/assigns_base_s10k.log) | 37 / 84 |
| @assigns de project, pass12_test_loop474.c (logs/assigns_loop474_s10k.log) | 40 / 85 |

Mesure @assigns : -wp -wp-rte -wp-prover alt-ergo:2.6.2 -wp-timeout 60 -wp-steps 10000 -wp-cache none -wp-fct project -wp-prop=@assigns. Execution unique ; les deux ensembles de buts different d'un but ; les buts portent des avertissements WP (Stronger).

## Limites

- Les mutations testees sont ponctuelles ; les buts echoues n'ont ete identifies individuellement que pour le mutant spectral < 0.
- logs/base_assigns.log est une trace interrompue (Ctrl-C), sans decompte final ; elle ne sert pas de mesure.
- Pas de lien demontre entre ce filtre et le solveur IMEX ; les journaux IMEX sont des traces brutes.

## Integrite

Manifeste : pass12/MANIFEST.sha256 (62 entrees). SHA-256 de l'archive v2 (pass12_step2g_archive_2026-12-16_v2.tar.gz, deposee sur Zenodo) : 616762e00a06ef6693c1c98ead703398c23bd36cc9d852304a59cfbe485ebc18
inventory_pass12_real.json : 6664b970ad38dee5da2a6894978f9275d1bc9eb13d24c25f8dae399b1659cdb9
