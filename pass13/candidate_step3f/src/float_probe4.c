/*@ requires \is_finite(a) && \is_finite(b) && \abs(a) <= 1.0e100 && \abs(b) <= 1.0e100;
    ensures \is_finite(\result) && \abs(\result) <= 2.1e100; */
static double add_x(double a, double b) { return a + b; }

/*@ requires \is_finite(x) && \abs(x) <= 1.0e100;
    ensures \is_finite(\result) && \abs(\result) <= 2.1e100; */
static double dbl_x(double x) { return 2.0 * x; }

/*@ requires \is_finite(a) && \is_finite(b) && \abs(a) <= 2.1e100 && \abs(b) <= 2.1e100;
    ensures \is_finite(\result) && \abs(\result) <= 4.3e100; */
static double sub_d(double a, double b) { return a - b; }

/*@ requires \is_finite(k) && \abs(k) <= 1.0e10 && \is_finite(d) && \abs(d) <= 4.3e100;
    ensures \is_finite(\result) && \abs(\result) <= 4.4e110; */
static double mul_k(double k, double d) { return k * d; }

/*@ requires \is_finite(a) && \is_finite(b) && \abs(a) <= 4.4e110 && \abs(b) <= 4.4e110;
    ensures \is_finite(\result) && \abs(\result) <= 9.0e110; */
static double add_p(double a, double b) { return a + b; }

/*@ requires \is_finite(w) && 0.0 < w && w <= 1.0e21 && \is_finite(s) && \abs(s) <= 9.0e110;
    ensures \is_finite(\result) && \abs(\result) <= 1.0e132; */
static double mul_w(double w, double s) { return w * s; }

/*@ requires \is_finite(ih2) && 0.0 < ih2 && ih2 <= 1.0e21;
    requires \is_finite(kx) && \abs(kx) <= 1.0e10;
    requires \is_finite(ky) && \abs(ky) <= 1.0e10;
    requires \is_finite(xc) && \abs(xc) <= 1.0e100;
    requires \is_finite(xip) && \abs(xip) <= 1.0e100;
    requires \is_finite(xim) && \abs(xim) <= 1.0e100;
    requires \is_finite(xjp) && \abs(xjp) <= 1.0e100;
    requires \is_finite(xjm) && \abs(xjm) <= 1.0e100;
    ensures \is_finite(\result) && \abs(\result) <= 1.0e132; */
double probe_full4(double ih2, double kx, double ky,
                   double xc, double xip, double xim, double xjp, double xjm) {
    double a  = dbl_x(xc);
    double dx = sub_d(add_x(xip, xim), a);
    double dy = sub_d(add_x(xjp, xjm), a);
    double p  = mul_k(kx, dx);
    double q  = mul_k(ky, dy);
    double s  = add_p(p, q);
    return mul_w(ih2, s);
}
