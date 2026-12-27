/*
 * qp.c -- a small dense quadratic program, for the package's own tests. It calls
 * BQPD the way another package does, through R_GetCCallable().
 */
#include <string.h>
#include "bqpd.h"
#include <R_ext/Rdynload.h>
#include <R_ext/Visibility.h>

/* v = H x, with H in the part of ws that BQPD leaves to this routine (wsc.kk) */
static void dense_gdotx(int *n, const double *x, const double *ws, const int *lws, double *v)
{
    for (int i = 0; i < *n; i++) {
        v[i] = 0;
        for (int j = 0; j < *n; j++) v[i] += ws[i + (size_t) j * *n] * x[j];
    }
}

/* minimize x'Hx/2 + g'x subject to bounds[1:n, ] on x and the others on Ax.
 * With break_restart, a second run restarts from damaged work arrays: BQPD
 * finds that out and stops. */
attribute_hidden SEXP C_qp(SEXP H, SEXP g, SEXP A, SEXP bounds, SEXP x0, SEXP break_restart)
{
    const bqpd_call_fn call = (bqpd_call_fn) R_GetCCallable("bqpd", BQPD_CALL_NAME);
    const int n = LENGTH(g), m = Rf_nrows(A), nm = n + m, nnz = n * (m + 1);

    /* the gradients of the objective and of the constraints, by columns */
    double *a = (double *) R_alloc(nnz, sizeof(double));
    int *la = (int *) R_alloc(1 + nnz + m + 2, sizeof(int));
    la[0] = nnz + 1;
    for (int j = 0; j <= m; j++) {
        la[la[0] + j] = j * n + 1;
        for (int i = 0; i < n; i++) {
            a[j * n + i] = (j == 0) ? REAL(g)[i] : REAL(A)[(j - 1) + (size_t) i * m];
            la[1 + j * n + i] = i + 1;
        }
    }
    la[la[0] + m + 1] = nnz + 1;

    int k = 0, kmax = n, mlp = 100, peq = 0, mode = 0, ifail = 0, iprint = 0, nout = 6, info[100] = {0};
    int stopped, *ls = (int *) R_alloc(nm, sizeof(int)), *lp = (int *) R_alloc(mlp, sizeof(int));
    for (int i = 0; i < nm; i++) ls[i] = i + 1;
    bqpd_wsc wsc = {0};
    wsc.kk = n * n;
    wsc.mxws = wsc.kk + kmax * (kmax + 9) / 2 + 7 * n + m + 5 * nnz;
    wsc.mxlws = kmax + 9 * n + m;
    double *ws = (double *) R_alloc(wsc.mxws, sizeof(double)), f = 0, fmin = -1e20;
    int *lws = (int *) R_alloc(wsc.mxlws, sizeof(int));
    double *work = (double *) R_alloc(n + 3 * (size_t) nm + mlp, sizeof(double));
    double *gradient = work, *r = gradient + n, *w = r + nm, *e = w + nm, *alp = e + nm;
    memset(work, 0, (n + 3 * (size_t) nm + mlp) * sizeof(double));
    memcpy(ws, REAL(H), (size_t) wsc.kk * sizeof(double));
    char message[256] = "";

    const char *names[] = {"x", "objective", "multipliers", "status", "message", ""};
    SEXP out = PROTECT(Rf_mkNamed(VECSXP, names));
    SET_VECTOR_ELT(out, 0, Rf_duplicate(x0));
    double *x = REAL(VECTOR_ELT(out, 0)), *bl = REAL(bounds), *bu = bl + nm;
    do {
        stopped = call(&wsc, 1e-12, dense_gdotx, message, sizeof message, &n, &m, &k, &kmax,
                       a, la, x, bl, bu, &f, &fmin, gradient, r, w, e, ls, alp, lp, &mlp, &peq,
                       ws, lws, &mode, &ifail, info, &iprint, &nout);
        if (mode == 3 || !Rf_asLogical(break_restart)) break;
        memset(e, 0, nm * sizeof(double));
        mode = 3;
    } while (!stopped);

    SET_VECTOR_ELT(out, 1, Rf_ScalarReal(f));
    SET_VECTOR_ELT(out, 2, Rf_allocVector(REALSXP, nm));
    double *y = REAL(VECTOR_ELT(out, 2));
    memset(y, 0, nm * sizeof(double));
    if (!stopped)
        for (int i = 0; i < n - k; i++) {      /* the active bounds; negative: the upper one */
            const int j = abs(ls[i]) - 1;
            y[j] = (ls[i] > 0) ? r[j] : -r[j];
        }
    SET_VECTOR_ELT(out, 3, Rf_ScalarInteger(stopped ? NA_INTEGER : ifail));
    SET_VECTOR_ELT(out, 4, Rf_mkString(message));
    UNPROTECT(1);
    return out;
}
