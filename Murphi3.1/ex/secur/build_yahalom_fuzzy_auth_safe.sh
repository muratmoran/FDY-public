#!/usr/bin/env bash
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
ROOT_DIR="$(cd "${SCRIPT_DIR}/../.." && pwd)"

cd "${ROOT_DIR}/src"
./fdy-verify ../ex/secur/yahalom_fuzzy_auth_safe.m

cd "${ROOT_DIR}"
g++ -std=c++11 -O2 \
  ex/secur/yahalom_fuzzy_auth_safe_driver.cpp \
  -Iinclude \
  -o ex/secur/yahalom_fuzzy_auth_safe_verifier

echo "Built: ex/secur/yahalom_fuzzy_auth_safe_verifier"
