(* Passe 10 - feuille Coq 1 : ensures_gauge (forme somme) *)
(* Contexte: tous les lemmes intermediaires sont prouves par WP (run19):
   - L1 somme partielle : |s - sum_at(phi0, i)| <= i * 3e-10
   - L2 arrondi division : |s - s1/total| <= 2e-10  (s = fl(s1/total))
   - L3 lien moyenne/somme : |s - sum_at(phi0,total)/total| <= 5e-10
   Objectif : |sum_at(phi, total)| <= 1e-9 * total  (total = N*N > 1)
   Strategie : la correction phi[k] = phi0[k] - s conserve la somme a
   total*s pres ; sum_at(phi,total) = sum_at(phi0,total) - total*s,
   donc |sum_at(phi,total)| = total * |s - sum_at(phi0,total)/total|
   <= total * 5e-10 <= 1e-9 * total. *)
Require Import Reals Lqa.
Lemma ensures_gauge :
  forall (total : positive) (phi phi0 : positive -> R) (s : R),
    total > 1 ->
    (forall k, 0 <= k < total -> phi k = phi0 k - s) ->
    Rabs (s - sum_at phi0 total / total) <= 5e-10 ->
    Rabs (sum_at phi total) <= 1e-9 * total.
Proof.
  intros total phi phi0 s H1 Hcorr Hmean.
  (* sum_at(phi,total) = sum_at(phi0,total) - total*s  (induction sur la somme) *)
  replace (sum_at phi total) with (sum_at phi0 total - total * s).
  - (* |S0 - total*s| = total * |S0/total - s| *)
    replace (sum_at phi0 total - total * s)
      with (total * (sum_at phi0 total / total - s)) by ring.
    rewrite Rabs_mult, Rabs_Rdiv.
    (* |total| = total, Rabs (1/total) = 1/total *)
    assert (Hpos : 0 < total) by lia.
    rewrite Rabs_pos_eq by lia.
    (* total * (1/total) * |S0 - s| ... puis Hmean apres symetrie de Rabs *)
    rewrite Rmult_1_r, Rinv_l by lia.  (* a ajuster selon la forme exacte *)
    rewrite Rabs_minus_sym.
    eapply Rle_trans; [apply Hmean | lra].
  - (* lemme auxiliaire : somme corrigee, par induction *) admit.
Admitted.
