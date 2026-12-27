#!/bin/bash
# Fetch the published BQPD libraries into tools/lib and their license into inst.
# For the maintainer, at a new BQPD release; needs the GitHub CLI. Then update the
# checksums in tools/lib/README.md with what this prints.
# Usage, in the top directory of the package: bash tools/get_libs.sh
set -eu
TAG='BQPD-v1.0.0+0'
T=$(mktemp -d)
one() {   # platform in the name of the archive, directory here
  F=BQPD.v1.0.0.$1-libgfortran5.tar.gz
  gh release download "$TAG" -R leyffer/BQPD_jll.jl -p "$F" -D "$T"
  mkdir -p "$T/$1" "tools/lib/$2"
  tar -xzf "$T/$F" -C "$T/$1"
  cp "$T/$1/lib/libbqpd.a" "tools/lib/$2/libbqpd.a"
  cp "$T/$1/share/licenses/BQPD/LICENSE" inst/LICENSE.BQPD
}
one aarch64-apple-darwin aarch64-apple-darwin
one x86_64-apple-darwin x86_64-apple-darwin
one aarch64-linux-gnu aarch64-linux
one x86_64-linux-gnu x86_64-linux
one x86_64-w64-mingw32 x86_64-w64-mingw32
# the musl libraries are the same files as the glibc ones
for a in aarch64 x86_64; do
  F=BQPD.v1.0.0.$a-linux-musl-libgfortran5.tar.gz
  gh release download "$TAG" -R leyffer/BQPD_jll.jl -p "$F" -D "$T"
  mkdir -p "$T/$a-musl"
  tar -xzf "$T/$F" -C "$T/$a-musl"
  cmp "$T/$a-musl/lib/libbqpd.a" "tools/lib/$a-linux/libbqpd.a"
done
chmod 644 tools/lib/*/libbqpd.a inst/LICENSE.BQPD
shasum -a 256 tools/lib/*/libbqpd.a
rm -rf "$T"
