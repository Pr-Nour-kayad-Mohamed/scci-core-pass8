(* Passe 10 - feuille Coq 2 : assert_13 (inegalite triangulaire) *)
Require Import Reals.
Lemma assert_13 :
  forall (total : positive) (phi phi0 : positive -> R) (s X : R),
    (forall k, 0 <= k < total -> Rabs (phi k - phi0 k + s) <= 3e-10) ->
    Rabs (X - s) <= 5e-10 ->
    forall k, 0 <= k < total ->
      Rabs (phi k - (phi0 k - X)) <= 8e-10.
Proof.
  intros total phi phi0 s X H1 H2 k Hk.
  (* reecriture en anneau : phi k - (phi0 k - X) = (phi k - phi0 k + s) + (X - s) *)
  replace (phi k - (phi0 k - X)) with ((phi k - phi0 k + s) + (X - s)) by ring.
  eapply Rle_trans; [apply Rabs_triang |].
  (* 3e-10 + 5e-10 = 8e-10 *)
  assert (Hb1 : Rabs (phi k - phi0 k + s) <= 3e-10) by (apply H1; lia).
  lra.
Qed.
