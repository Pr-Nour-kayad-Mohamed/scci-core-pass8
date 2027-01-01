/*@ requires \is_finite(a) && \is_finite(b) && \abs(a) <= 1.0e100 && \abs(b) <= 1.0e100;
    ensures \is_finite(\result) && \abs(\result) <= 3.0e100; */
double probe_add(double a, double b) { return a + b; }

/*@ requires \is_finite(k) && \abs(k) <= 1.0e10 && \is_finite(s) && \abs(s) <= 5.0e100;
    ensures \is_finite(\result) && \abs(\result) <= 1.0e111; */
double probe_mul(double k, double s) { return k * s; }

/*@ requires \is_finite(a) && \abs(a) <= 1.0e100;
    requires \is_finite(b) && \abs(b) <= 1.0e100;
    requires \is_finite(c) && \abs(c) <= 1.0e100;
    ensures \is_finite(\result) && \abs(\result) <= 5.0e100; */
double probe_stencil(double a, double b, double c) { return a + b - 2.0*c; }
