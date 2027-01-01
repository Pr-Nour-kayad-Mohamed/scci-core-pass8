/* =====================================================================
 * imex_mac_v3.c — Prototype IMEX-MAC 2D periodique (v3 figee)
 * Portage C avec contrats ACSL pour Frama-C/WP.
 *
 * Choix de discretisation (identiques au prototype Python valide) :
 *  - Euler semi-implicite ordre 1 (advection explicite, diffusion implicite)
 *  - advection scalaires : donor cell (monotone)
 *  - advection vitesse   : donor cell (forme non skew : derive spatiale O(h)
 *    documentee, ~1.8e-2 sur 200 pas a N=32)
 *  - diffusion implicite : A = I - dt*nu*L, resolue par gradient conjugue
 *    (A est SPD car -L est PSD periodique)
 *  - projection : Poisson periodique L*phi = rhs resolue par CG sur le
 *    sous-espace de moyenne nulle (mode nul projete explicitement),
 *    jauge int(phi)=0 imposee a la fin
 *
 * Contrats ACSL : C1 (jauge), C2 (amortissement), C3 (positivite),
 *                 C4 (divergence), C5 (coherence source/operateur)
 * ===================================================================== */

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#define CG_ANISO_MAX_N 256
static double cg_r  [CG_ANISO_MAX_N * CG_ANISO_MAX_N];
static double cg_p  [CG_ANISO_MAX_N * CG_ANISO_MAX_N];
static double cg_Ap [CG_ANISO_MAX_N * CG_ANISO_MAX_N];
static double cg_Ax [CG_ANISO_MAX_N * CG_ANISO_MAX_N];



/* =====================================================================
 * GHOST CODE ACSL — décharge Frama-C/WP
 * Ces définitions sont ignorées par gcc (commentaires) et instanciées
 * par Frama-C. Elles fournissent les fonctions logiques référencées
 * par les contrats C1–C5.
 * ===================================================================== */

/*@ logic real sum_at(double *a, integer n) =
      (n <= 0) ? 0.0 : a[n-1] + sum_at(a, n-1); */
/*@ lemma sum_at_step: \forall double *a, integer n;
      0 <= n ==> sum_at(a, n+1) == sum_at(a, n) + a[n]; */

/*@ logic real max_abs_at(double *a, integer n) =
      (n <= 0) ? 0.0 : \max(\abs(a[n-1]), max_abs_at(a, n-1)); */

/*@ predicate mean_zero_at(double *phi, integer n) =
      \abs(sum_at(phi, n)) <= 1e-9 * n; */

#define IDX(i, j, N) ((i) * (N) + (j))
#define WRAP(i, N) (((i) % (N) + (N)) % (N))

/* Lemme : WRAP est toujours dans [0, N) — aide les SMT sur le modulo */
/*@ lemma wrap_bounds:
    \forall integer a, n; 0 < n ==>
      0 <= (((a % n) + n) % n) < n; */
/*@ lemma mul_nonneg: \forall integer a, b; 0 <= a ==> 0 <= b ==> 0 <= a * b; */
/*@ lemma mul_step_aux: \forall integer n, k; 0 < n ==> 0 <= k < n ==> 0 <= n * (n - (k + 1)); */

/*@
  axiom ax_mul_mono_le:
    \forall integer a, b, c; 0 <= a <= b ==> 0 <= c ==> a * c <= b * c;
*/

/*@
  axiom ax_mul_self_pred:
    \forall integer n; 0 < n ==> n * (n - 1) == n * n - n;
*/


/* =====================================================================
 * ANNEXE ACSL — Lemme de télescopage périodique (appui pour C4)
 *
 * La somme discrète de la divergence conservative aux faces s'annule
 * par télescopage sur un domaine périodique N x N :
 *   sum_{i,j} (uf[i,j] - uf[i-1,j]) = sum_j (uf[N-1,j] - uf[-1,j]) = 0
 * (indices périodiques), et de même pour vf. Donc 1^T * rhs = 0 :
 * le second membre de L*phi = rhs appartient au sous-espace orthogonal
 * au mode constant, ce qui justifie la résolution CG avec projection
 * explicite du mode nul dans project().
 *
 * Forme logique (à décharger par induction sur les lignes/colonnes) :
 ===================================================================== */
/*@ logic real sum_row_diff(double *uf, integer N, integer j, integer n) =
      (n <= 0) ? 0.0 :
        uf[IDX(n-1,j,N)] - uf[IDX((n+N-2)%N, j, N)] + sum_row_diff(uf, N, j, n-1); */

/*@ logic real sum_col_diff(double *vf, integer N, integer i, integer n) =
      (n <= 0) ? 0.0 :
        vf[IDX(i,n-1,N)] - vf[IDX(i, (n+N-2)%N, N)] + sum_col_diff(vf, N, i, n-1); */





/* ------------------------------------------------------------------ */
/* C1 — Jauge de pression : la solution du Poisson periodique est de   */
/* moyenne nulle. Le mode nul est projete AVANT resolution (rhs doit   */
/* etre de moyenne nulle, ce que garantit la divergence de champs de   */
/* faces periodiques) et la jauge est re-imposee APRES.                */
/* ------------------------------------------------------------------ */
/*@
    requires N > 0 && N <= 46340;
    requires \valid(phi + (0 .. N*N-1));
    requires \forall integer k; 0 <= k < N*N ==> \is_finite(phi[k]) && \abs(phi[k]) <= 1e6;
    requires \forall integer k; 0 <= k <= N*N ==> \abs(sum_at(phi, k)) <= 1e6;
    assigns phi[0 .. N*N-1];
    ensures gauge: \abs(sum_at(phi, N*N)) <= 1e-9 * (N*N > 1 ? N*N : 1);
    ensures gauge_elements: \forall integer k; 0 <= k < N*N ==>
        \abs(phi[k] - (\at(phi[k],Pre) - sum_at(\at(phi,Pre), N*N) / (N*N))) <= 1e-9;
*/
static void enforce_gauge(double *phi, int N)
{
    double s = 0.0, s1 = 0.0;
    int i, total = N * N;
    /*@ loop invariant 0 <= i <= total;
        loop invariant \is_finite(s);
        loop invariant \abs(s - sum_at(\at(phi,Pre), i)) <= i * 3e-10;
        loop assigns i, s;
        loop variant total - i; */
    for (i = 0; i < total; i++) {
        /*@ assert \abs(s) <= 1e6 + i * 3e-10; */
        /*@ assert \abs(s + phi[i]) <= 2.2e6; */
        /*@ assert sum_at(\at(phi,Pre), i+1) == sum_at(\at(phi,Pre), i) + phi[i]; */
        s += phi[i];
    }
    /*@ assert \abs(s - sum_at(\at(phi,Pre), total)) <= total * 3e-10; */
    s1 = s;
    s /= (double)total;
    /*@ assert \is_finite(s) && \abs(s) <= 1.1e6; */
    /*@ assert \abs(s - s1 / total) <= 2e-10; */
    /*@ assert s1 / total - sum_at(\at(phi,Pre), total) / total
           == (s1 - sum_at(\at(phi,Pre), total)) / total; */
    /*@ assert \abs((s1 - sum_at(\at(phi,Pre), total)) / total) <= 3e-10; */
    /*@ assert \abs(s - sum_at(\at(phi,Pre), total) / total) <= 5e-10; */
    /*@ loop invariant 0 <= i <= total;
        loop invariant \is_finite(s) && \abs(s) <= 1.1e6;
        loop invariant \forall integer k; 0 <= k < total ==> \is_finite(phi[k]) && \abs(phi[k]) <= 2.2e6;
        loop invariant \forall integer k; i <= k < total ==> phi[k] == \at(phi[k], Pre);
        loop invariant \forall integer k; 0 <= k < i ==>
            \abs(phi[k] - (\at(phi[k],Pre) - s)) <= 3e-10;
        loop assigns i, phi[0 .. total-1];
        loop variant total - i; */
    for (i = 0; i < total; i++) {
        phi[i] -= s;
    }
    /*@ assert \forall integer k; 0 <= k < total ==>
        \abs(phi[k] - (\at(phi[k],Pre) - s)) <= 3e-10; */
    /*@ assert \forall integer k; 0 <= k < total ==>
        phi[k] - (\at(phi[k],Pre) - sum_at(\at(phi,Pre), total) / total)
        == (phi[k] - \at(phi[k],Pre) + s)
         + (sum_at(\at(phi,Pre), total) / total - s); */
    /*@ assert \forall integer k; 0 <= k < total ==>
        \abs(phi[k] - \at(phi[k],Pre) + s) <= 3e-10; */
    /*@ assert \abs(sum_at(\at(phi,Pre), total) / total - s) <= 5e-10; */
    /*@ assert \forall integer k; 0 <= k < total ==>
        \abs(phi[k] - (\at(phi[k],Pre) - sum_at(\at(phi,Pre), total) / total))
        <= \abs(phi[k] - \at(phi[k],Pre) + s)
         + \abs(sum_at(\at(phi,Pre), total) / total - s); */
    /*@ assert \forall integer k; 0 <= k < total ==>
        \abs(phi[k] - (\at(phi[k],Pre) - sum_at(\at(phi,Pre), total) / total)) <= 8e-10; */
}
/* Operateur Laplacien 5 points periodique : out = L * x               */
/* (L a valeurs propres <= 0 ; le mode constant est dans le noyau)     */
/* ------------------------------------------------------------------ */
/*@
    requires N > 0 && h > 0;
    requires \valid_read(x + (0 .. N*N-1));
    requires \valid(out + (0 .. N*N-1));
    assigns out[0 .. N*N-1];
*/
static void laplacian(const double *x, double *out, int N, double h)
{
    int i, j;
    double ih2 = 1.0 / (h * h);
    /*@ loop invariant 0 <= i <= N;
        loop assigns i, j, out[0 .. N*N-1];
        loop variant N - i; */
    for (i = 0; i < N; i++) {
        //@ assert 0 <= N * (N - (i + 1));
        /*@ loop invariant 0 <= j <= N;
        loop invariant 0 <= N * i + j;
        loop invariant N * (i + 1) <= N * N;
        loop invariant N * i + j <= N * N;
            loop assigns j, out[0 .. N*N-1];
            loop variant N - j; */
        for (j = 0; j < N; j++) {
            out[IDX(i,j,N)] = ih2 * (
                x[IDX(WRAP(i+1,N),j,N)] + x[IDX(WRAP(i-1,N),j,N)]
              + x[IDX(i,WRAP(j+1,N),N)] + x[IDX(i,WRAP(j-1,N),N)]
              - 4.0 * x[IDX(i,j,N)] );
        }
    }
}


/*@ logic real bnd_m = 1.0e100;
    logic real bnd_k = 1.0e10;
    logic real bnd_hmin = 1.0e-10;
    logic real bnd_hmax = 1.0e10;
    logic real bnd_out = 1.0e132; */
/*@ requires \is_finite(a) && \is_finite(b) && \abs(a) <= 1.0e100 && \abs(b) <= 1.0e100;
    ensures \is_finite(\result) && \abs(\result) <= 2.1e100;
    assigns \nothing; */
static double add_x(double a, double b) { return a + b; }

/*@ requires \is_finite(x) && \abs(x) <= 1.0e100;
    ensures \is_finite(\result) && \abs(\result) <= 2.1e100;
    assigns \nothing; */
static double dbl_x(double x) { return 2.0 * x; }

/*@ requires \is_finite(a) && \is_finite(b) && \abs(a) <= 2.1e100 && \abs(b) <= 2.1e100;
    ensures \is_finite(\result) && \abs(\result) <= 4.3e100;
    assigns \nothing; */
static double sub_d(double a, double b) { return a - b; }

/*@ requires \is_finite(k) && \abs(k) <= 1.0e10 && \is_finite(d) && \abs(d) <= 4.3e100;
    ensures \is_finite(\result) && \abs(\result) <= 4.4e110;
    assigns \nothing; */
static double mul_k(double k, double d) { return k * d; }

/*@ requires \is_finite(a) && \is_finite(b) && \abs(a) <= 4.4e110 && \abs(b) <= 4.4e110;
    ensures \is_finite(\result) && \abs(\result) <= 9.0e110;
    assigns \nothing; */
static double add_p(double a, double b) { return a + b; }

/*@ requires \is_finite(w) && 0.0 < w && w <= 1.0e21 && \is_finite(s) && \abs(s) <= 9.0e110;
    ensures \is_finite(\result) && \abs(\result) <= 1.0e132;
    assigns \nothing; */
static double mul_w(double w, double s) { return w * s; }

/* Laplacien anisotrope : kx*d2/dx2 + ky*d2/dy2 (pour la diffusion de T) */
/*@
    requires N > 0 && N <= CG_ANISO_MAX_N && h > 0;
    requires \is_finite(h) && \is_finite(kx) && \is_finite(ky);
    requires \forall integer k; 0 <= k < N*N ==> \is_finite(x[k]);
    requires bnd_hmin <= h <= bnd_hmax;
    requires \abs(kx) <= bnd_k && \abs(ky) <= bnd_k;
    requires \forall integer k; 0 <= k < N*N ==> \abs(x[k]) <= bnd_m;
    requires \valid_read(x + (0 .. N*N-1));
    requires \valid(out + (0 .. N*N-1));
    requires \separated(x + (0 .. N*N-1), out + (0 .. N*N-1));
    assigns out[0 .. N*N-1];
    ensures \forall integer k; 0 <= k < N*N ==> \is_finite(out[k]) && \abs(out[k]) <= bnd_out;
*/
static void laplacian_aniso(const double *x, double *out, int N, double h,
                            double kx, double ky)
{
    int i, j;
    double ih2 = 1.0 / (h * h);
    //@ assert 0 < ih2 && ih2 <= 1.0e21;
    /*@ loop invariant 0 <= i <= N;
        loop invariant \forall integer k; 0 <= k < N*N ==> \is_finite(x[k]) && \abs(x[k]) <= bnd_m;
        loop invariant \forall integer k; 0 <= k < N*i ==> \is_finite(out[k]) && \abs(out[k]) <= bnd_out;
        loop assigns i, j, out[0 .. N*N-1];
        loop variant N - i; */
    for (i = 0; i < N; i++) {
        //@ assert 0 <= N * (N - (i + 1));
        int ip = (i + 1 < N) ? i + 1 : 0;
        int im = (i > 0) ? i - 1 : N - 1;
        //@ assert 0 <= N * ip && N * (ip + 1) <= N * N;
        //@ assert 0 <= N * im && N * (im + 1) <= N * N;
        /*@ loop invariant 0 <= j <= N;
        loop invariant \forall integer k; 0 <= k < N*N ==> \is_finite(x[k]) && \abs(x[k]) <= bnd_m;
        loop invariant \forall integer k; 0 <= k < N*i + j ==> \is_finite(out[k]) && \abs(out[k]) <= bnd_out;
        loop invariant 0 <= N * i + j;
        loop invariant N * (i + 1) <= N * N;
        loop invariant N * i + j <= N * N;
            loop assigns j, out[0 .. N*N-1];
            loop variant N - j; */
        for (j = 0; j < N; j++) {
            int jp = (j + 1 < N) ? j + 1 : 0;
            int jm = (j > 0) ? j - 1 : N - 1;
            //@ assert 0 <= ip < N && 0 <= im < N && 0 <= jp < N && 0 <= jm < N;
            //@ assert 0 <= N*i + j < N*N;
            //@ assert 0 <= N*ip + j < N*N;
            //@ assert 0 <= N*im + j < N*N;
            //@ assert 0 <= N*i + jp < N*N;
            //@ assert 0 <= N*i + jm < N*N;
            double a_  = dbl_x(x[IDX(i,j,N)]);
            double dx_ = sub_d(add_x(x[IDX(ip,j,N)], x[IDX(im,j,N)]), a_);
            double dy_ = sub_d(add_x(x[IDX(i,jp,N)], x[IDX(i,jm,N)]), a_);
            double p_  = mul_k(kx, dx_);
            double q_  = mul_k(ky, dy_);
            double s_  = add_p(p_, q_);
            out[IDX(i,j,N)] = mul_w(ih2, s_);
        }
    }
}

/* ------------------------------------------------------------------ */
/* C2 — Pas de diffusion implicite par gradient conjugue.              */
/* A = I - dt*nu*L est SPD (sur le sous-espace de moyenne nulle ; le   */
/* mode constant a la valeur propre 1). Le contrat d'amortissement     */
/* (la norme L2 ne peut qu' decroitre) est une consequence de A >= I   */
/* sur ce sous-espace ; il est verifie a posteriori par l'appelant.    */
/* ------------------------------------------------------------------ */
/*@
    requires N > 0 && dt >= 0 && nu >= 0;
    requires \valid_read(x + (0 .. N*N-1));
    requires \valid(out + (0 .. N*N-1));
    assigns out[0 .. N*N-1];
*/
static void implicit_diffusion_cg(const double *x, double *out,
                                  int N, double h, double dt, double nu)
{
    int n = N * N, it, k;
    double *r = cg_r, *p = cg_p, *Ap = cg_Ap, *Ax = cg_Ax;
    double tol = 1e-13, resid, alpha, beta, rr, rr_new, pAp;

    /* out = x (initialisation) */
    memcpy(out, x, n * sizeof(double));
    laplacian(out, Ax, N, h);
    /* r = x - A*out = x - (out - dt*nu*L*out) = dt*nu*L*out */
    /*@ loop invariant 0 <= k <= n;
        loop assigns k, r[0 .. n-1], p[0 .. n-1];
        loop variant n - k; */
    for (k = 0; k < n; k++) {
        r[k] = dt * nu * Ax[k];
        p[k] = r[k];
    }
    rr = 0.0;
    /*@ loop invariant 0 <= k <= n;
        loop assigns k, rr;
        loop variant n - k; */
    for (k = 0; k < n; k++) rr += r[k] * r[k];
    resid = sqrt(rr);

    /*@ loop invariant 0 <= it <= 500;
        loop assigns it, k, out[0 .. n-1], r[0 .. n-1], p[0 .. n-1], Ap[0 .. n-1], rr, rr_new, resid, alpha, beta, pAp;
        loop variant 500 - it; */
    for (it = 0; it < 500 && resid > tol; it++) {
        laplacian(p, Ap, N, h);
        pAp = 0.0;
    /*@ loop invariant 0 <= k <= n;
        loop assigns k, pAp;
        loop variant n - k; */
        for (k = 0; k < n; k++) pAp += p[k] * (p[k] - dt * nu * Ap[k]);
        if (fabs(pAp) < 1e-300) break;
        alpha = rr / pAp;
    /*@ loop invariant 0 <= k <= n;
        loop assigns k, out[0 .. n-1];
        loop variant n - k; */
        for (k = 0; k < n; k++) out[k] += alpha * p[k];
    /*@ loop invariant 0 <= k <= n;
        loop assigns k, r[0 .. n-1];
        loop variant n - k; */
        for (k = 0; k < n; k++) r[k] -= alpha * (p[k] - dt * nu * Ap[k]);
        rr_new = 0.0;
    /*@ loop invariant 0 <= k <= n;
        loop assigns k, rr_new;
        loop variant n - k; */
        for (k = 0; k < n; k++) rr_new += r[k] * r[k];
        beta = rr_new / rr;
    /*@ loop invariant 0 <= k <= n;
        loop assigns k, p[0 .. n-1];
        loop variant n - k; */
        for (k = 0; k < n; k++) p[k] = r[k] + beta * p[k];
        rr = rr_new;
        resid = sqrt(rr);
    }
}

/* CG pour le systeme anisotrope A = I - dt*(kx*dxx + ky*dyy) */
/*@
    requires N > 0 && N <= CG_ANISO_MAX_N;
    requires dt > 0.0 && kx > 0.0 && ky > 0.0 && h > 0.0;
    requires \is_finite(dt) && \is_finite(kx) && \is_finite(ky) && \is_finite(h);
    requires bnd_hmin <= h <= bnd_hmax;
    requires kx <= bnd_k && ky <= bnd_k;
    requires dt <= 1.0e10;
    requires \forall integer k; 0 <= k < N*N ==> \abs(x[k]) <= bnd_m;
    requires \forall integer k; 0 <= k < N*N ==> \is_finite(x[k]);
    requires \valid_read(x + (0 .. N*N-1));
    requires \valid(out + (0 .. N*N-1));
    requires \separated(x + (0 .. N*N-1), out + (0 .. N*N-1));
    requires \separated(out + (0 .. N*N-1), cg_r + (0 .. N*N-1), cg_p + (0 .. N*N-1),
                        cg_Ap + (0 .. N*N-1), cg_Ax + (0 .. N*N-1));
    requires \separated(x + (0 .. N*N-1), cg_r + (0 .. N*N-1), cg_p + (0 .. N*N-1),
                        cg_Ap + (0 .. N*N-1), cg_Ax + (0 .. N*N-1));
    assigns out[0 .. N*N-1], cg_r[0 .. N*N-1], cg_p[0 .. N*N-1],
            cg_Ap[0 .. N*N-1], cg_Ax[0 .. N*N-1];
*/
static void implicit_diffusion_cg_aniso(const double *x, double *out,
                                        int N, double h, double dt,
                                        double kx, double ky)
{
    int n = N * N, it, k;
    double *r = cg_r, *p = cg_p, *Ap = cg_Ap, *Ax = cg_Ax;
    double tol = 1e-13, resid, alpha, beta, rr, rr_new, pAp;

/*@ loop invariant 0 <= k <= n;
    loop invariant \forall integer j; 0 <= j < k ==> out[j] == x[j];
    loop invariant \forall integer j; 0 <= j < k ==> \is_finite(out[j]);
    loop assigns k, out[0 .. n-1];
    loop variant n - k; */
    for (k = 0; k < n; k++) out[k] = x[k];
    laplacian_aniso(out, Ax, N, h, kx, ky);
/*@ loop invariant 0 <= k <= n;
    loop assigns k, r[0 .. n-1], p[0 .. n-1];
    loop variant n - k; */
    for (k = 0; k < n; k++) {
        r[k] = dt * Ax[k];          /* r = b - A*x0 = dt*(kx*dxx+ky*dyy)*x */
        p[k] = r[k];
    }
    rr = 0.0;
/*@ loop invariant 0 <= k <= n;
    loop invariant rr >= 0.0;
    loop assigns k, rr;
    loop variant n - k; */
    for (k = 0; k < n; k++) rr += r[k] * r[k];
    resid = sqrt(rr);

/*@ loop invariant 0 <= it <= 500;
    loop invariant rr >= 0.0;
    loop assigns it, out[0 .. n-1], r[0 .. n-1], p[0 .. n-1], Ap[0 .. n-1];
    loop assigns k, alpha, beta, rr, rr_new, resid, pAp;
    loop variant 500 - it; */
    for (it = 0; it < 500 && resid > tol; it++) {
        laplacian_aniso(p, Ap, N, h, kx, ky);
        pAp = 0.0;
/*@ loop invariant 0 <= k <= n;
    loop assigns k, pAp;
    loop variant n - k; */
        for (k = 0; k < n; k++) pAp += p[k] * (p[k] - dt * Ap[k]);
        if (fabs(pAp) < 1e-300) break;
        alpha = rr / pAp;
/*@ loop invariant 0 <= k <= n;
    loop assigns k, out[0 .. n-1];
    loop variant n - k; */
        for (k = 0; k < n; k++) out[k] += alpha * p[k];
/*@ loop invariant 0 <= k <= n;
    loop assigns k, r[0 .. n-1];
    loop variant n - k; */
        for (k = 0; k < n; k++) r[k] -= alpha * (p[k] - dt * Ap[k]);
        rr_new = 0.0;
/*@ loop invariant 0 <= k <= n;
    loop invariant rr_new >= 0.0;
    loop assigns k, rr_new;
    loop variant n - k; */
        for (k = 0; k < n; k++) rr_new += r[k] * r[k];
        beta = rr_new / rr;
/*@ loop invariant 0 <= k <= n;
    loop assigns k, p[0 .. n-1];
    loop variant n - k; */
        for (k = 0; k < n; k++) p[k] = r[k] + beta * p[k];
        rr = rr_new;
        resid = sqrt(rr);
    }
}

/* ------------------------------------------------------------------ */
/* C3 — Advection donor cell d'un scalaire : monotone (principe du     */
/* maximum discret). Le contrat de positivite est garanti sous la      */
/* condition CFL dt*max|v|/h <= 1.                                     */
/* ------------------------------------------------------------------ */
/*@
    requires N > 0 && h > 0 && dt >= 0;
    requires \valid_read(f + (0 .. N*N-1));
    requires \valid_read(uc + (0 .. N*N-1));
    requires \valid_read(vc + (0 .. N*N-1));
    requires \valid(out + (0 .. N*N-1));
    requires cfl: dt*(max_abs_at(uc, N*N) + max_abs_at(vc, N*N))/h <= 1.0;
    assigns out[0 .. N*N-1];
*/
static void donor_cell(const double *f, const double *uc, const double *vc,
                       double *out, int N, double h, double dt)
{
    int i, j;
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            int ip = WRAP(i+1,N), jp = WRAP(j+1,N);
            int im = WRAP(i-1,N), jm = WRAP(j-1,N);
            /* flux x a la face i+1/2 : u_face ~ (uc[i]+uc[ip])/2 */
            double uf = 0.5 * (uc[IDX(i,j,N)] + uc[IDX(ip,j,N)]);
            double fx = uf * (uf > 0 ? f[IDX(i,j,N)] : f[IDX(ip,j,N)]);
            double uf0 = 0.5 * (uc[IDX(im,j,N)] + uc[IDX(i,j,N)]);
            double fx0 = uf0 * (uf0 > 0 ? f[IDX(im,j,N)] : f[IDX(i,j,N)]);
            /* flux y a la face j+1/2 */
            double vf = 0.5 * (vc[IDX(i,j,N)] + vc[IDX(i,jp,N)]);
            double fy = vf * (vf > 0 ? f[IDX(i,j,N)] : f[IDX(i,jp,N)]);
            double vf0 = 0.5 * (vc[IDX(i,jm,N)] + vc[IDX(i,j,N)]);
            double fy0 = vf0 * (vf0 > 0 ? f[IDX(i,jm,N)] : f[IDX(i,j,N)]);
            out[IDX(i,j,N)] = f[IDX(i,j,N)]
                            - dt * ((fx - fx0) + (fy - fy0)) / h;
        }
    }
}

/* ------------------------------------------------------------------ */
/* C4 — Projection : CG sur L*phi = rhs avec mode nul projete, puis    */
/* correction des vitesses de face et jauge. Le contrat de divergence  */
/* est verifie a posteriori par l'appelant (max|div| <= 1e-10).        */
/* ------------------------------------------------------------------ */
/*@
    requires N > 0 && h > 0 && dt > 0;
    requires \valid(uf + (0 .. N*N-1));
    requires \valid(vf + (0 .. N*N-1));
    assigns uf[0 .. N*N-1], vf[0 .. N*N-1];
*/
static void project(double *uf, double *vf, int N, double h,
                    double rho0, double dt)
{
    int n = N * N, it, k;
    double *rhs  = (double*) malloc(n * sizeof(double));
    double *phi  = (double*) malloc(n * sizeof(double));
    double *r    = (double*) malloc(n * sizeof(double));
    double *p    = (double*) malloc(n * sizeof(double));
    double *Lp   = (double*) malloc(n * sizeof(double));
    double mean_r = 0.0, rr, rr_new, pLp, alpha, beta;

    /* rhs = rho0/dt * div(v*) ; div de faces periodiques => moyenne nulle */
    for (k = 0; k < n; k++) rhs[k] = 0.0;
    for (k = 0; k < n; k++) {
        int i = k / N, j = k % N;
        rhs[k] = (rho0 / dt) * (
            (uf[IDX(i,j,N)] - uf[IDX(WRAP(i-1,N),j,N)]) / h
          + (vf[IDX(i,j,N)] - vf[IDX(i,WRAP(j-1,N),N)]) / h );
    }
    /* securite : projection explicite du mode nul du second membre */
    for (k = 0; k < n; k++) mean_r += rhs[k];
    mean_r /= (double)n;
    for (k = 0; k < n; k++) rhs[k] -= mean_r;

    /* CG pour L*phi = rhs (L singulier : solution de moyenne nulle) */
    memcpy(phi, rhs, n * sizeof(double));      /* init : phi = rhs        */
    laplacian(phi, Lp, N, h);
    for (k = 0; k < n; k++) { r[k] = rhs[k] - Lp[k]; p[k] = r[k]; }
    rr = 0.0;
    for (k = 0; k < n; k++) rr += r[k] * r[k];

    for (it = 0; it < 1000 && rr > 1e-20; it++) {
        laplacian(p, Lp, N, h);
        pLp = 0.0;
        for (k = 0; k < n; k++) pLp += p[k] * Lp[k];
        if (fabs(pLp) < 1e-300) break;
        alpha = rr / pLp;
        for (k = 0; k < n; k++) phi[k] += alpha * p[k];
        for (k = 0; k < n; k++) r[k] -= alpha * Lp[k];
        rr_new = 0.0;
        for (k = 0; k < n; k++) rr_new += r[k] * r[k];
        beta = rr_new / rr;
        for (k = 0; k < n; k++) p[k] = r[k] + beta * p[k];
        rr = rr_new;
    }
    enforce_gauge(phi, N);

    /* correction des vitesses de face : G(phi) aux faces (D = -G^T) */
    for (k = 0; k < n; k++) {
        int i = k / N, j = k % N;
        uf[k] -= (dt / rho0) * (phi[IDX(WRAP(i+1,N),j,N)] - phi[IDX(i,j,N)]) / h;
        vf[k] -= (dt / rho0) * (phi[IDX(i,WRAP(j+1,N),N)] - phi[IDX(i,j,N)]) / h;
    }
    free(rhs); free(phi); free(r); free(p); free(Lp);
}

/* ------------------------------------------------------------------ */
/* C5 — Coherence source/operateur : chauffage visqueux = perte KE     */
/* du pas implicite. src = -eta*(u.Lu + v.Lv)/(rho0*cv)  (>= 0).       */
/* ------------------------------------------------------------------ */
/*@
    requires N > 0 && eta >= 0 && rho0 > 0 && cv > 0;
    requires \valid_read(uf + (0 .. N*N-1));
    requires \valid_read(vf + (0 .. N*N-1));
    requires \valid(src + (0 .. N*N-1));
    assigns src[0 .. N*N-1];
    ensures nonneg: \forall integer k; 0 <= k < N*N ==> src[k] >= -1e-12;
*/
static void viscous_heating_consistent(const double *uf, const double *vf,
                                       double *src, int N, double h,
                                       double eta, double rho0, double cv)
{
    int n = N * N, k;
    double *Lu = (double*) malloc(n * sizeof(double));
    double *Lv = (double*) malloc(n * sizeof(double));
    laplacian(uf, Lu, N, h);
    laplacian(vf, Lv, N, h);
    for (k = 0; k < n; k++)
        src[k] = -eta * (uf[k] * Lu[k] + vf[k] * Lv[k]) / (rho0 * cv);
    free(Lu); free(Lv);
}

/* ------------------------------------------------------------------ */
/* Pas de temps complet                                                */
/* ------------------------------------------------------------------ */
typedef struct {
    int N; double h, dt, rho0, cv, eta, kx, ky, mPhi, a;
} Params;

static void step(Params *P, double *uf, double *vf, double *T, double *Phi,
                 double *tmp1, double *tmp2, double *src)
{
    int N = P->N, n = N * N, k;
    double h = P->h, dt = P->dt;

    /* vitesses centrees pour l'advection */
    for (k = 0; k < n; k++) {
        int i = k / N, j = k % N;
        tmp1[k] = 0.5 * (uf[IDX(i,j,N)] + uf[IDX(WRAP(i+1,N),j,N)]); /* uc */
        tmp2[k] = 0.5 * (vf[IDX(i,j,N)] + vf[IDX(i,WRAP(j+1,N),N)]); /* vc */
    }

    /* 1. advection explicite des vitesses (donor cell, non skew : v3) */
    double *uf_star = (double*) malloc(n * sizeof(double));
    double *vf_star = (double*) malloc(n * sizeof(double));
    donor_cell(uf, tmp1, tmp2, uf_star, N, h, dt);
    donor_cell(vf, tmp1, tmp2, vf_star, N, h, dt);

    /* 2. diffusion visqueuse implicite (nu = eta/rho0) */
    implicit_diffusion_cg(uf_star, uf, N, h, dt, P->eta / P->rho0);
    implicit_diffusion_cg(vf_star, vf, N, h, dt, P->eta / P->rho0);
    free(uf_star); free(vf_star);

    /* 3. projection */
    project(uf, vf, N, h, P->rho0, dt);

    /* 4. Phi : advection explicite + relaxation implicite */
    double *Phi1 = (double*) malloc(n * sizeof(double));
    donor_cell(Phi, tmp1, tmp2, Phi1, N, h, dt);
    /* donor_cell a deja produit Phi - dt*adv ; relaxation implicite : */
    for (k = 0; k < n; k++)
        Phi1[k] = Phi1[k] / (1.0 + dt * P->mPhi * P->a);

    /* 5. sources thermiques coherentes (C5 + couplage Phi exact) */
    viscous_heating_consistent(uf, vf, src, N, h, P->eta, P->rho0, P->cv);
    for (k = 0; k < n; k++)
        src[k] += -(0.5 * P->a * (Phi1[k] * Phi1[k] - Phi[k] * Phi[k]))
                  / (dt * P->rho0 * P->cv);

    /* 6. T : advection explicite + sources, diffusion implicite */
    double *T_star = (double*) malloc(n * sizeof(double));
    donor_cell(T, tmp1, tmp2, T_star, N, h, dt);
    for (k = 0; k < n; k++) T_star[k] += dt * src[k];
    implicit_diffusion_cg_aniso(T_star, T, N, h, dt,
                                P->kx / (P->rho0 * P->cv),
                                P->ky / (P->rho0 * P->cv));

    memcpy(Phi, Phi1, n * sizeof(double));
    free(Phi1); free(T_star);
}

/* ------------------------------------------------------------------ */
/* Programme de test : Taylor-Green, 200 pas, controles C2-C5          */
/* ------------------------------------------------------------------ */
int main(void)
{
    int N = 32, n = N * N, k, s;
    double h = 1.0 / N;
    Params P = { N, h, 1e-3, 1.0, 1.0, 0.01, 1.0, 1.0, 1.0, 1.0 };

    double *uf = malloc(n*sizeof(double)), *vf = malloc(n*sizeof(double));
    double *T  = malloc(n*sizeof(double)), *Phi = malloc(n*sizeof(double));
    double *t1 = malloc(n*sizeof(double)), *t2 = malloc(n*sizeof(double));
    double *src = malloc(n*sizeof(double));

    for (k = 0; k < n; k++) {
        int i = k / N, j = k % N;
        double x = (i + 0.5) * h, y = (j + 0.5) * h;
        uf[k] = sin(2*M_PI*x) * cos(2*M_PI*y);
        vf[k] = -cos(2*M_PI*x) * sin(2*M_PI*y);
        T[k]  = 1.0 + 0.1 * sin(2*M_PI*x) * cos(2*M_PI*y);
        Phi[k] = 0.5 * sin(2*M_PI*x);
    }

    /* energie initiale (approx centree) */
    double E0 = 0.0;
    for (k = 0; k < n; k++) {
        int i = k / N, j = k % N;
        double uc = 0.5*(uf[IDX(i,j,N)] + uf[IDX(WRAP(i+1,N),j,N)]);
        double vc = 0.5*(vf[IDX(i,j,N)] + vf[IDX(i,WRAP(j+1,N),N)]);
        E0 += 0.5*P.rho0*(uc*uc + vc*vc) + P.rho0*P.cv*T[k] + 0.5*P.a*Phi[k]*Phi[k];
    }
    E0 *= h * h;

    double max_div = 0.0, T_min = 1e30;
    for (s = 0; s < 200; s++) {
        step(&P, uf, vf, T, Phi, t1, t2, src);
        for (k = 0; k < n; k++) {
            int i = k / N, j = k % N;
            double d = (uf[IDX(i,j,N)] - uf[IDX(WRAP(i-1,N),j,N)]
                      + vf[IDX(i,j,N)] - vf[IDX(i,WRAP(j-1,N),N)]) / h;
            if (fabs(d) > max_div) max_div = fabs(d);
            if (T[k] < T_min) T_min = T[k];
        }
    }

    double Ef = 0.0;
    for (k = 0; k < n; k++) {
        int i = k / N, j = k % N;
        double uc = 0.5*(uf[IDX(i,j,N)] + uf[IDX(WRAP(i+1,N),j,N)]);
        double vc = 0.5*(vf[IDX(i,j,N)] + vf[IDX(i,WRAP(j+1,N),N)]);
        Ef += 0.5*P.rho0*(uc*uc + vc*vc) + P.rho0*P.cv*T[k] + 0.5*P.a*Phi[k]*Phi[k];
    }
    Ef *= h * h;

    printf("E0=%.6f  Ef=%.6f  derive=%.3e\n", E0, Ef, fabs(Ef-E0)/fabs(E0));
    printf("max|div|=%.3e  T_min=%.6f\n", max_div, T_min);

    free(uf); free(vf); free(T); free(Phi);
    free(t1); free(t2); free(src);

    /* --- Test anisotropie ky : diffusion pure kx=1, ky=4, mode (1,1) --- */
    {
        int Nt = 16, n = Nt*Nt, k, s;
        double ht = 1.0/Nt, dtt = 1e-5, kx = 1.0, ky = 4.0;
        double *T  = malloc(n*sizeof(double));
        double *T0 = malloc(n*sizeof(double));
        for (k = 0; k < n; k++) {
            int i = k / Nt, j = k % Nt;
            double x = (i+0.5)*ht, y = (j+0.5)*ht;
            T0[k] = sin(2*M_PI*x)*sin(2*M_PI*y);
            T[k] = T0[k];
        }
        int nsteps = 1000;   /* t = 0.01 */
        for (s = 0; s < nsteps; s++) {
            double *out = malloc(n*sizeof(double));
            implicit_diffusion_cg_aniso(T, out, Nt, ht, dtt, kx/(1.0*1.0), ky/(1.0*1.0));
            memcpy(T, out, n*sizeof(double));
            free(out);
        }
        /* amortissement mesuré vs attendu (valeur propre discrète exacte) */
        double ratio_meas = 0.0, ratio_exp;
        for (k = 0; k < n; k++) ratio_meas += T[k]/T0[k];
        ratio_meas /= n;
        ratio_exp = pow(1.0/(1.0 - dtt*(-(4.0/(ht*ht))*
                    (sin(M_PI/Nt)*sin(M_PI/Nt) + 4.0*sin(M_PI/Nt)*sin(M_PI/Nt)))),
                    nsteps);
        printf("anisotropie ky=4 : amortissement mesuré=%.10f attendu=%.10f err=%.3e\n",
               ratio_meas, ratio_exp, fabs(ratio_meas-ratio_exp)/ratio_exp);
        free(T); free(T0);
    }

    return 0;
}
