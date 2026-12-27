## BQPD through the C interface that other packages use (src/qp.c)
qp <- bqpd:::qp
I2 <- diag(2)
no_rows <- function(n) matrix(0, 0, n)

## convex: min (x1 - 1)^2/2 + (x2 - 2)^2/2 - 5/2 subject to x1 + x2 <= 1. x* = (0, 1),
## with multiplier -1 on the upper bound of the constraint.
r <- qp(I2, c(-1, -2), matrix(1, 1, 2), c(-5, -5, -1e20), c(5, 5, 1))
expect_equal(r$status, 0L)
expect_equal(r$x, c(0, 1))
expect_equal(r$objective, -1.5)
expect_equal(r$multipliers, c(0, 0, -1))
expect_equal(r$message, "")

## the solution inside all bounds: no active constraint
r <- qp(I2, c(-1, -2), matrix(1, 1, 2), c(-5, -5, -1e20), c(5, 5, 100))
expect_equal(r$x, c(1, 2))
expect_equal(r$multipliers, c(0, 0, 0))

## indefinite: min x1 x2 + (x1 - x2)/10 on a box. x* = (-5, 5)
r <- qp(matrix(c(0, 1, 1, 0), 2), c(0.1, -0.1), no_rows(2), c(-5, -5), c(5, 5))
expect_equal(r$status, 0L)
expect_equal(r$x, c(-5, 5))
expect_equal(r$objective, -26)

## a linear program: max x1 + 2 x2 subject to x1 + x2 <= 4, x1 + 3 x2 <= 6, x >= 0
r <- qp(matrix(0, 2, 2), c(-1, -2), matrix(c(1, 1, 1, 3), 2), c(0, 0, -1e20, -1e20), c(1e20, 1e20, 4, 6))
expect_equal(r$status, 0L)
expect_equal(r$x, c(3, 1))
expect_equal(r$multipliers, c(0, 0, -0.5, -0.5))

## an equation, and a larger problem with an indefinite Hessian: a point where
## Hx + g = (I, A')y, with y of the right sign at each active bound
n <- 30; m <- 8
idx <- outer(1:n, 1:n)
H <- cos(idx); g <- sin(1:n)
A <- sin(outer(1:m, 1:n, function(i, j) i * j + j))
lower <- c(rep(-1, n), 0, rep(-2, m - 1)); upper <- c(rep(1, n), 0, rep(2, m - 1))
r <- qp(H, g, A, lower, upper)
expect_equal(r$status, 0L)
Ax <- c(r$x, A %*% r$x)
expect_true(all(Ax >= lower - 1e-10 & Ax <= upper + 1e-10))
expect_equal(Ax[n + 1], 0)
expect_equal(c(H %*% r$x + g), r$multipliers[1:n] + c(t(A) %*% r$multipliers[-(1:n)]))
eq <- lower == upper
expect_true(all(abs(Ax - lower)[r$multipliers > 1e-9 & !eq] < 1e-9))
expect_true(all(abs(Ax - upper)[r$multipliers < -1e-9 & !eq] < 1e-9))
expect_true(min(eigen(H, symmetric = TRUE)$values) < 0)

## what is not solved has its own status
expect_equal(qp(matrix(0, 1, 1), 1, no_rows(1), -1e20, 1e20)$status, 1L)                    # unbounded
expect_equal(qp(diag(1), 0, no_rows(1), 1, -1)$status, 2L)                                  # lower > upper
expect_equal(qp(I2, c(0, 0), matrix(1, 1, 2), c(0, 0, -2), c(1, 1, -1))$status, 3L)         # infeasible

## An internal error of BQPD, which ends the process in Fortran, comes back as a
## message, prints nothing, and the next problem is solved.
for (i in 1:3) {
  out <- capture.output(
    r <- qp(I2, c(-1, -2), matrix(1, 1, 2), c(-5, -5, -1e20), c(5, 5, 100), break_restart = TRUE))
  expect_equal(r$status, NA_integer_)
  expect_true(grepl("internal error (malfunction in reset sequence in start_up)", r$message, fixed = TRUE))
  expect_equal(out, character())
}
expect_equal(qp(I2, c(-1, -2), matrix(1, 1, 2), c(-5, -5, -1e20), c(5, 5, 1))$x, c(0, 1))
