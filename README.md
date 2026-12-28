# bqpd

[BQPD](https://github.com/leyffer/BQPD_jll.jl), by Roger Fletcher, solves
quadratic programs with a null-space active-set method. The Hessian need not be
positive semidefinite. This package makes its compiled library callable from the
C code of other R packages.

## Installation

```r
install.packages("bqpd", repos = "https://bnaras.r-universe.dev")
```

**No separate installation of BQPD is needed**: the package includes the compiled
library for macOS (arm64, x86_64), Linux (x86_64, aarch64; glibc and musl) and
Windows (x86_64).

The command above installs a ready-made package on macOS and Windows. To install
from GitHub instead, with `remotes::install_github("bnaras/bqpd")`, you need the
usual tools for R packages with C code (Xcode command line tools on macOS, Rtools
on Windows).

BQPD cannot be compiled from source, because its source is not public. For another
platform, look for a compiled library among the
[releases of BQPD_jll.jl](https://github.com/leyffer/BQPD_jll.jl/releases): there
are some for FreeBSD, 32-bit Linux and Windows, and Linux on ARM, POWER and RISC-V
(not tried with this package), and none for Windows on arm64 or WebAssembly.
Unpack the file `BQPD.v1.0.0.<your platform>-libgfortran5.tar.gz`, and install with
the full path of its directory `lib`:

```sh
R CMD INSTALL --configure-vars='LIB_DIR=/path/to/lib' bqpd
```

## Use with Uno

The package [Uno](https://github.com/bnaras/Uno) uses BQPD when `bqpd` is
installed (from Uno 3.0.0-1 on). Its sequential quadratic programming presets,
such as `"filtersqp"`, then solve their subproblems with BQPD, as they do in the
other interfaces of Uno and in CVXPY, instead of HiGHS, which solves convex
quadratic programs only. There is nothing to load or to set. Without `bqpd`, Uno
works as before, with HiGHS.

## Use from C

`inst/include/bqpd_api.h` describes the one routine that the package registers,
and `src/qp.c` is a complete example. The package has no R functions of its own.

## Why this package is not on CRAN

CRAN takes packages with their source only, and the source of BQPD is not public.
The compiled libraries are published under the BSD 3-clause license;
`tools/lib/README.md` says where each file comes from.

## License

BSD 3-clause, for the package and for BQPD; see `inst/COPYRIGHTS` and
`inst/LICENSE.BQPD`.
