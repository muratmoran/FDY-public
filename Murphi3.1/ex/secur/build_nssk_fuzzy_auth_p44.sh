#!/usr/bin/env bash
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
ROOT_DIR="$(cd "${SCRIPT_DIR}/../.." && pwd)"

cd "${ROOT_DIR}/src"
./fdy-verify ../ex/secur/nssk_fuzzy_auth_p44.m

cd "${ROOT_DIR}"
g++ -std=c++11 -O2 \
  ex/secur/nssk_fuzzy_auth_p44_driver.cpp \
  fuzzy/fuzzy_number.cpp \
  fuzzy/fuzzy_ops.cpp \
  -Iinclude \
  -o ex/secur/nssk_fuzzy_auth_p44_verifier

echo "Built: ex/secur/nssk_fuzzy_auth_p44_verifier"
