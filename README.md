# bqpd

[BQPD](https://github.com/leyffer/BQPD_jll.jl), by Roger Fletcher, solves
quadratic programs with a null-space active-set method. The Hessian need not be
positive semidefinite. This package makes its compiled library callable from the
C code of other R packages.

## Use with Uno

The package [Uno](https://github.com/bnaras/Uno) uses BQPD when `bqpd` is
installed (from Uno 3.0.0-1 on). Its sequential quadratic programming presets,
such as `"filtersqp"`, then solve their subproblems with BQPD, as they do in the
other interfaces of Uno and in CVXPY, instead of HiGHS, which solves convex
quadratic programs only. There is nothing to load or to set.

## Use from C

`inst/include/bqpd_api.h` describes the one routine that the package registers,
and `src/qp.c` is a complete example. The package has no R functions of its own.

## Why this package is not on CRAN

The source of BQPD is not public. Its authors publish compiled libraries under the
BSD 3-clause license, and the package includes those for the platforms of R:
macOS (arm64, x86_64), Linux (x86_64, aarch64; glibc and musl) and Windows
(x86_64). There is none for WebAssembly or for Windows on arm64.
`tools/lib/README.md` says where each file comes from. To use another build:

```sh
R CMD INSTALL --configure-vars='LIB_DIR=<directory with libbqpd.a>' bqpd
```

## License

BSD 3-clause, for the package and for BQPD; see `inst/COPYRIGHTS` and
`inst/LICENSE.BQPD`.
