/*@ requires \is_finite(h) && 1.0e-10 <= h && h <= 1.0e10;
    ensures \is_finite(\result) && 0.0 < \result; */
double probe_ih2(double h) { return 1.0 / (h * h); }

/*@ requires \is_finite(ih2) && 0.0 < ih2 && ih2 <= 1.0e21;
    requires \is_finite(kx) && \abs(kx) <= 1.0e10;
    requires \is_finite(ky) && \abs(ky) <= 1.0e10;
    requires \is_finite(xc) && \abs(xc) <= 1.0e100;
    requires \is_finite(xip) && \abs(xip) <= 1.0e100;
    requires \is_finite(xim) && \abs(xim) <= 1.0e100;
    requires \is_finite(xjp) && \abs(xjp) <= 1.0e100;
    requires \is_finite(xjm) && \abs(xjm) <= 1.0e100;
    ensures \is_finite(\result); */
double probe_full(double ih2, double kx, double ky,
                  double xc, double xip, double xim, double xjp, double xjm) {
    return ih2 * (kx * (xip + xim - 2.0 * xc) + ky * (xjp + xjm - 2.0 * xc));
}
