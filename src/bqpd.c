/*
 * bqpd.c -- the one entry point of the compiled BQPD library for other packages,
 * and the routines the library needs from outside. The interface is described in
 * inst/include/bqpd_api.h.
 */
#include <setjmp.h>
#include <stdio.h>
#include <string.h>
#include "bqpd.h"
#include <R_ext/Rdynload.h>
#include <R_ext/Visibility.h>

/* the two common blocks that a caller of BQPD sets */
extern bqpd_wsc F77_NAME(wsc);
extern struct {
    double eps, tol, emin;
} F77_NAME(epsc);

void F77_NAME(bqpd)(
    const int *n, const int *m, int *k, int *kmax, double *a, int *la, double *x,
    double *bl, double *bu, double *f, double *fmin, double *g, double *r, double *w,
    double *e, int *ls, double *alp, int *lp, int *mlp, int *peq, double *ws, int *lws,
    const int *mode, int *ifail, int *info, int *iprint, int *nout);

/* the run in progress: BQPD is not reentrant, so there is at most one */
static bqpd_gdotx_fn current_gdotx = NULL;
static jmp_buf stop_target;
static char last_text[128];          /* the last text that BQPD wrote */

/* ---- what the library needs from outside ----------------------------------
 * Hidden, so that the library binds to these when the package is linked. (On
 * Linux, a visible one gives way to that of the libgfortran that R has loaded.) */

/* BQPD calls this for every product with the Hessian */
attribute_hidden void F77_SUB(gdotx)(int *n, const double *x, const double *ws, const int *lws,
                                     double *v)
{
    current_gdotx(n, x, ws, lws, v);
}

/* The output routines of the Fortran runtime. BQPD writes to the standard
 * output, which is not R's: these write nothing, but keep the last text, which
 * is the reason when BQPD gives up. */
attribute_hidden void _gfortran_st_write(void *unit) { }
attribute_hidden void _gfortran_st_write_done(void *unit) { }
attribute_hidden void _gfortran_transfer_integer_write(void *unit, void *value, int kind) { }
attribute_hidden void _gfortran_transfer_real_write(void *unit, void *value, int kind) { }
attribute_hidden void _gfortran_transfer_array_write(void *unit, void *array, int kind, size_t length) { }
attribute_hidden void _gfortran_transfer_character_write(void *unit, void *text, size_t length)
{
    if (length > sizeof last_text - 1) length = sizeof last_text - 1;
    memcpy(last_text, text, length);
    last_text[length] = '\0';
}

/* BQPD ends the process with STOP on an internal error. This one goes back to
 * bqpd_call(); only frames of BQPD are left on the way. */
NORET attribute_hidden void _gfortran_stop_string(const char *text, size_t length, int quiet)
{
    longjmp(stop_target, 1);
}

/* ---- the entry point ------------------------------------------------------ */

attribute_hidden int bqpd_call(
    bqpd_wsc *wsc, double tol, bqpd_gdotx_fn gdotx, char *message, size_t message_size,
    const int *n, const int *m, int *k, int *kmax, double *a, int *la, double *x,
    double *bl, double *bu, double *f, double *fmin, double *g, double *r, double *w,
    double *e, int *ls, double *alp, int *lp, int *mlp, int *peq, double *ws, int *lws,
    const int *mode, int *ifail, int *info, int *iprint, int *nout)
{
    F77_NAME(wsc) = *wsc;
    F77_NAME(epsc).tol = tol;      /* eps and emin keep BQPD's own values */
    current_gdotx = gdotx;
    last_text[0] = '\0';
    if (setjmp(stop_target) != 0) {
        snprintf(message, message_size, "BQPD stopped with an internal error (%s)", last_text);
        return 1;
    }
    F77_CALL(bqpd)(n, m, k, kmax, a, la, x, bl, bu, f, fmin, g, r, w, e, ls, alp, lp, mlp,
                   peq, ws, lws, mode, ifail, info, iprint, nout);
    *wsc = F77_NAME(wsc);
    return 0;
}

static const R_CallMethodDef call_methods[] = {
    {"C_qp", (DL_FUNC) &C_qp, 6},
    {NULL, NULL, 0}
};

attribute_visible void R_init_bqpd(DllInfo *dll)
{
    R_registerRoutines(dll, NULL, call_methods, NULL, NULL);
    R_useDynamicSymbols(dll, FALSE);
    R_forceSymbols(dll, TRUE);
    R_RegisterCCallable("bqpd", BQPD_CALL_NAME, (DL_FUNC) bqpd_call);
}
