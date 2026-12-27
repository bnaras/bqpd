/*
 * bqpd_api.h -- how the C code of another package calls BQPD through the
 * package 'bqpd':
 *
 *   bqpd_call_fn call = (bqpd_call_fn) R_GetCCallable("bqpd", BQPD_CALL_NAME);
 *
 * after the namespace of 'bqpd' has been loaded. Copy this file, so that your
 * package can be built where 'bqpd' is not installed. src/qp.c of this package is
 * a complete example.
 *
 * BQPD minimizes f(x) = x'Gx/2 + c'x subject to bl <= (x, A'x) <= bu, where G need
 * not be positive semidefinite; it then finds a local solution. It is documented
 * in the comments of its Fortran source and in R. Fletcher, "Stable reduced
 * Hessian updates for indefinite quadratic programming", Mathematical Programming
 * 87 (2000), 251-264.
 */
#ifndef BQPD_API_H
#define BQPD_API_H

#include <stddef.h>

/* The name carries the version of this interface: a package that finds it also
 * finds these arguments. */
#define BQPD_CALL_NAME "bqpd_call_v1"

/* BQPD's common block WSC, in and out: the lengths of ws and lws (mxws, mxlws)
 * and of their first parts, which BQPD leaves to gdotx (kk, ll). */
typedef struct {
    int kk, ll, kkk, lll, mxws, mxlws;
} bqpd_wsc;

/* v = G x; ws and lws are the arrays given to BQPD. It must return normally: no
 * C++ exception and no R error may leave it, and it may not call BQPD. */
typedef void (*bqpd_gdotx_fn)(int *n, const double *x, const double *ws,
                              const int *lws, double *v);

/* One run of BQPD. `tol` is the relative accuracy (TOL of its common block EPSC).
 * From `n` on, the arguments are BQPD's own. BQPD keeps its state in common blocks:
 * one run at a time, and for a warm start (mode > 1) no other run in between.
 * Nothing is printed, whatever `iprint` is.
 *
 * Returns 0 when BQPD has returned. Its outcome is in `ifail`: 0 solution found,
 * 1 unbounded, 2 bl > bu, 3 infeasible, 4 incorrect argument, 5 mlp too small,
 * 6 kmax too small, 7 ws or lws too small, 8 too many restarts.
 *
 * Returns 1 when BQPD gave up on an internal error, where its Fortran code would
 * have ended the process. `message` then has the reason; the other arguments are
 * in an undefined state. */
typedef int (*bqpd_call_fn)(
    bqpd_wsc *wsc, double tol, bqpd_gdotx_fn gdotx, char *message, size_t message_size,
    const int *n, const int *m, int *k, int *kmax, double *a, int *la, double *x,
    double *bl, double *bu, double *f, double *fmin, double *g, double *r, double *w,
    double *e, int *ls, double *alp, int *lp, int *mlp, int *peq, double *ws, int *lws,
    const int *mode, int *ifail, int *info, int *iprint, int *nout);

#endif
