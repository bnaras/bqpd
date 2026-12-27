/* bqpd.h -- shared by bqpd.c and qp.c */
#ifndef BQPD_H
#define BQPD_H

#include <R.h>
#include <Rinternals.h>
#include "../inst/include/bqpd_api.h"

SEXP C_qp(SEXP H, SEXP g, SEXP A, SEXP bounds, SEXP x0, SEXP break_restart);

#endif
