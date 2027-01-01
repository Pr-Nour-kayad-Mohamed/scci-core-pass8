/*@ requires \is_finite(ih2) && 0.0 < ih2 && ih2 <= 1.0e21;
    requires \is_finite(kx) && \abs(kx) <= 1.0e10;
    requires \is_finite(ky) && \abs(ky) <= 1.0e10;
    requires \is_finite(xc) && \abs(xc) <= 1.0e100;
    requires \is_finite(xip) && \abs(xip) <= 1.0e100;
    requires \is_finite(xim) && \abs(xim) <= 1.0e100;
    requires \is_finite(xjp) && \abs(xjp) <= 1.0e100;
    requires \is_finite(xjm) && \abs(xjm) <= 1.0e100;
    ensures \is_finite(\result) && \abs(\result) <= 1.0e132; */
double probe_full3(double ih2, double kx, double ky,
                   double xc, double xip, double xim, double xjp, double xjm) {
    double a = 2.0 * xc;
    //@ assert \is_finite(a) && \abs(a) <= 2.1e100;
    double t1 = xip + xim;
    //@ assert \is_finite(t1) && \abs(t1) <= 2.1e100;
    double dx = t1 - a;
    //@ assert \is_finite(dx) && \abs(dx) <= 4.3e100;
    double t2 = xjp + xjm;
    //@ assert \is_finite(t2) && \abs(t2) <= 2.1e100;
    double dy = t2 - a;
    //@ assert \is_finite(dy) && \abs(dy) <= 4.3e100;
    double p = kx * dx;
    //@ assert \is_finite(p) && \abs(p) <= 4.4e110;
    double q = ky * dy;
    //@ assert \is_finite(q) && \abs(q) <= 4.4e110;
    double s = p + q;
    //@ assert \is_finite(s) && \abs(s) <= 9.0e110;
    return ih2 * s;
}
