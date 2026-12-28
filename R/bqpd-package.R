#' bqpd: the quadratic programming solver BQPD for other packages
#'
#' BQPD, by Roger Fletcher, solves quadratic programs with a null-space
#' active-set method. The Hessian need not be positive semidefinite; BQPD then
#' finds a local solution. This package makes its compiled library callable from
#' the C code of other packages. It has no R functions of its own.
#'
#' @section Use with Uno:
#' The package \pkg{Uno} uses BQPD when \pkg{bqpd} is installed. Its sequential
#' quadratic programming presets, such as `"filtersqp"`, then solve their
#' subproblems with BQPD, as they do in the other interfaces of Uno, instead of
#' HiGHS, which solves convex quadratic programs only. There is nothing to load
#' or to set.
#'
#' @section Use from C:
#' The package registers one routine with `R_RegisterCCallable()`. The header file
#' `bqpd_api.h`, printed by the example below, describes it; `src/qp.c` in the
#' source of the package is a complete example.
#'
#' @section The compiled library:
#' No separate installation of BQPD is needed: this package includes the compiled
#' library for macOS (arm64, x86_64), Linux (x86_64, aarch64) and Windows
#' (x86_64). The source of BQPD is not public, so it cannot be compiled from
#' source. The library comes from <https://github.com/leyffer/BQPD_jll.jl> and is
#' distributed under the BSD 3-clause license; see the file `LICENSE.BQPD` of this
#' package. For another platform, look for a compiled library there, and install
#' this package with
#' `R CMD INSTALL --configure-vars='LIB_DIR=/path/to/lib' bqpd`, where the path is
#' the full path of the directory with `libbqpd.a`.
#'
#' @references
#' Fletcher, R. (2000). Stable reduced Hessian updates for indefinite quadratic
#' programming. *Mathematical Programming*, 87(2), 251-264.
#' \doi{10.1007/s101070050113}
#'
#' @examples
#' # the C interface
#' cat(readLines(system.file("include", "bqpd_api.h", package = "bqpd")), sep = "\n")
#' @useDynLib bqpd, .registration = TRUE
#' @keywords internal
"_PACKAGE"

# A small dense quadratic program, for the tests (src/qp.c):
#   minimize x'Hx/2 + g'x  subject to  lower <= (x, Ax) <= upper
# `status` is BQPD's ifail, or NA when it stopped with an internal error; then
# `message` has the reason. A multiplier is positive at a lower bound and negative
# at an upper one, so that Hx + g = (I, A')y at a solution.
qp <- function(H, g, A, lower, upper, x0 = numeric(length(g)), break_restart = FALSE) {
  storage.mode(H) <- storage.mode(A) <- "double"
  .Call(C_qp, H, as.double(g), A, cbind(as.double(lower), as.double(upper)),
        as.double(x0), break_restart)
}
