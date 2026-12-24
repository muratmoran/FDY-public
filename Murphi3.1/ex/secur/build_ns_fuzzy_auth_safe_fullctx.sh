#!/usr/bin/env bash
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
ROOT_DIR="$(cd "${SCRIPT_DIR}/../.." && pwd)"

cd "${ROOT_DIR}/src"
./fdy-verify ../ex/secur/ns_fuzzy_auth_safe_fullctx.m

cd "${ROOT_DIR}"
g++ -std=c++11 -O2 \
  ex/secur/ns_fuzzy_auth_safe_fullctx_driver.cpp \
  -Iinclude \
  -o ex/secur/ns_fuzzy_auth_safe_fullctx_verifier

echo "Built: ex/secur/ns_fuzzy_auth_safe_fullctx_verifier"
