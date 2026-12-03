(* Passe 10 - feuille Coq 1 : ensures_gauge (propriete principale du jaugeage) *)
Require Import ZArith Reals Lia Lra.

Fixpoint sum_at (f : nat -> R) (n : nat) : R :=
  match n with
  | O => 0
  | S m => f m + sum_at f m
  end.

Fixpoint rnat (n : nat) : R :=
  match n with
  | O => 0
  | S m => 1 + rnat m
  end.

Lemma rnat_nonneg : forall n : nat, (0 <= rnat n)%R.
Proof. induction n as [|m IH]; simpl; lra. Qed.

Lemma rnat_pos : forall n : nat, 0 < n -> (0 < rnat n)%R.
Proof.
  intros n H. destruct n as [|m]; [ lia | ].
  simpl. pose proof (rnat_nonneg m). lra.
Qed.

Lemma sum_corr :
  forall (phi phi0 : nat -> R) (s : R) (n : nat),
    (forall k : nat, k < n -> phi k = (phi0 k - s)%R) ->
    sum_at phi n = (sum_at phi0 n - rnat n * s)%R.
Proof.
  intros phi phi0 s n. induction n as [|m IH]; intros H.
  - simpl. ring.
  - simpl. rewrite IH by (intros k Hk; apply H; lia).
    rewrite H by lia.
    ring.
Qed.

Lemma ensures_gauge :
  forall (total : nat) (phi phi0 : nat -> R) (s : R),
    total > 1 ->
    (forall k : nat, (0 <= k < total)%nat -> phi k = (phi0 k - s)%R) ->
    (Rabs (s - sum_at phi0 total / rnat total) <= 5e-10)%R ->
    (Rabs (sum_at phi total) <= 1e-9 * rnat total)%R.
Proof.
  intros total phi phi0 s H1 Hcorr Hmean.
  assert (Hsum : sum_at phi total = (sum_at phi0 total - rnat total * s)%R).
  { apply sum_corr. intros k Hk. apply Hcorr. lia. }
  assert (Heq : (sum_at phi0 total - rnat total * s)%R = (rnat total * (sum_at phi0 total / rnat total - s))%R).
  { field. assert (Hn : (0 < rnat total)%R) by (apply rnat_pos; lia). lra. }
  rewrite Hsum. rewrite Heq.
  rewrite Rabs_mult.
  rewrite (Rabs_pos_eq (rnat total)) by apply rnat_nonneg.
  rewrite Rabs_minus_sym.
  apply (Rle_trans _ (rnat total * 5e-10)%R).
  - apply (Rmult_le_compat_l (rnat total) (Rabs (s - sum_at phi0 total / rnat total)) (5e-10)%R).
    + apply rnat_nonneg.
    + exact Hmean.
  - assert (Hpos : (0 <= rnat total)%R) by apply rnat_nonneg. lra.
Qed.
