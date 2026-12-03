(* Passe 10 - feuille Coq 2 : assert_13 (inegalite triangulaire) *)
Require Import ZArith Reals Lia Lra.

Lemma assert_13 :
  forall (total : Z) (phi phi0 : Z -> R) (s X : R),
    (forall k : Z, (0 <= k < total)%Z ->
                   (Rabs (phi k - phi0 k + s) <= 3e-10)%R) ->
    (Rabs (X - s) <= 5e-10)%R ->
    forall k : Z, (0 <= k < total)%Z ->
      (Rabs (phi k - (phi0 k - X)) <= 8e-10)%R.
Proof.
  intros total phi phi0 s X H1 H2 k Hk.
  (* reecriture en anneau : phi k - (phi0 k - X) = (phi k - phi0 k + s) + (X - s) *)
  replace ((phi k - (phi0 k - X)))%R
    with ((phi k - phi0 k + s) + (X - s))%R by ring.
  eapply Rle_trans; [apply Rabs_triang |].
  (* 3e-10 + 5e-10 = 8e-10 *)
  assert (Hb1 : (Rabs (phi k - phi0 k + s) <= 3e-10)%R) by (apply H1; lia).
  lra.
Qed.
