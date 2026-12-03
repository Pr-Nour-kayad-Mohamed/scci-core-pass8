#!/usr/bin/env bash
# Archive passe 10 — enforce_gauge 57/59, gauge_elements prouvee, 2 feuilles Coq
set -e
ARCH=scci_core_pass10
rm -rf "$ARCH" "$ARCH.tar.gz"
mkdir -p "$ARCH/code" "$ARCH/verification" "$ARCH/coq"

# 1. Code final + sauvegarde d'etat valide
cp pass10/imex_mac_v4.c "$ARCH/code/"
cp pass10/imex_mac_v4.c.bak_run19 "$ARCH/code/"

# 2. Traçabilité WP : logs des runs de clôture
for l in run17.log run18.log run19.log; do
  [ -f "pass10/$l" ] && cp "pass10/$l" "$ARCH/verification/"
done

# 3. Feuilles Coq (squelettes de réassemblage)
cp pass10/coq_ensures_gauge.v "$ARCH/coq/"
cp pass10/coq_assert_13.v "$ARCH/coq/"

# 4. Pièces de dépôt
[ -f README_deposit.md ] && cp README_deposit.md "$ARCH/"
[ -f RESERVE_fp_model.md ] && cp RESERVE_fp_model.md "$ARCH/"
[ -f CITATION.cff ] && cp CITATION.cff "$ARCH/"
[ -f zenodo_metadata.json ] && cp zenodo_metadata.json "$ARCH/"

# 5. Manifeste d'intégrité
( cd "$ARCH" && find . -type f ! -name SHA256SUMS.txt -printf '%P\n' | sort | xargs sha256sum > SHA256SUMS.txt && sha256sum -c SHA256SUMS.txt )
tar czf "$ARCH.tar.gz" "$ARCH"
sha256sum "$ARCH.tar.gz" | tee pass10_archive_sha256.txt
echo "Archive prête : $ARCH.tar.gz"
