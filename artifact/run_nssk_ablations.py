#!/usr/bin/env python3
from __future__ import annotations

import csv
import re
import subprocess
from pathlib import Path
from typing import Dict, List

ROOT = Path(__file__).resolve().parents[1]
MURPHI = ROOT / "Murphi3.1"
SECUR = MURPHI / "ex" / "secur"
SRC = MURPHI / "src"
LOGS = ROOT / "artifact" / "logs"
TABLES = ROOT / "artifact" / "tables"

LEVEL_SWEEP = [21, 51, 101, 200, 255]


def run_cmd(cmd: List[str], cwd: Path, log_name: str, check: bool = True) -> str:
    LOGS.mkdir(parents=True, exist_ok=True)
    out = subprocess.run(cmd, cwd=str(cwd), text=True, capture_output=True)
    text = out.stdout + out.stderr
    (LOGS / log_name).write_text(text, encoding="utf-8")
    if check and out.returncode != 0:
        raise RuntimeError(f"Command failed ({out.returncode}): {' '.join(cmd)}")
    return text


def parse_verifier(text: str) -> Dict[str, object]:
    status = "unknown"
    invariant = ""
    if "No error found." in text:
        status = "pass"
    else:
        m = re.search(r'Invariant\s+"([^"]+)"\s+failed\.', text)
        if m:
            status = "fail"
            invariant = m.group(1)

    ms = re.search(r"size of each state is\s+(\d+)\s+bits", text)
    m = re.search(r"(\d+) states,\s+(\d+) rules fired in\s+([0-9.]+)s", text)
    return {
        "status": status,
        "invariant": invariant,
        "states": int(m.group(1)) if m else -1,
        "rules": int(m.group(2)) if m else -1,
        "runtime_s": float(m.group(3)) if m else -1.0,
        "state_bits": int(ms.group(1)) if ms else -1,
    }


def write_csv(path: Path, rows: List[Dict[str, object]], fields: List[str]) -> None:
    path.parent.mkdir(parents=True, exist_ok=True)
    with path.open("w", newline="", encoding="utf-8") as f:
        w = csv.DictWriter(f, fieldnames=fields)
        w.writeheader()
        w.writerows(rows)


def build_custom_nssk_real42(exe_name: str, levels: int, sigma_decimals: int) -> None:
    run_cmd(["./mu", "../ex/secur/nssk_fuzzy_auth.m"], SRC, f"mu_{exe_name}.log")
    run_cmd(
        [
            "g++", "-std=c++11", "-O2",
            f"-DFDY_MEMBERSHIP_LEVELS={levels}",
            f"-DFDY_SIGMA_DECIMALS={sigma_decimals}",
            "ex/secur/nssk_fuzzy_auth_driver.cpp",
            "fuzzy/fuzzy_number.cpp",
            "fuzzy/fuzzy_ops.cpp",
            "-Iinclude",
            "-o", f"ex/secur/{exe_name}",
        ],
        MURPHI,
        f"build_{exe_name}.log",
    )


def build_custom_nssk_real44(exe_name: str, levels: int, sigma_decimals: int) -> None:
    run_cmd(["./mu", "../ex/secur/nssk_fuzzy_auth_p44.m"], SRC, f"mu_{exe_name}.log")
    run_cmd(
        [
            "g++", "-std=c++11", "-O2",
            f"-DFDY_MEMBERSHIP_LEVELS={levels}",
            f"-DFDY_SIGMA_DECIMALS={sigma_decimals}",
            "ex/secur/nssk_fuzzy_auth_p44_driver.cpp",
            "fuzzy/fuzzy_number.cpp",
            "fuzzy/fuzzy_ops.cpp",
            "-Iinclude",
            "-o", f"ex/secur/{exe_name}",
        ],
        MURPHI,
        f"build_{exe_name}.log",
    )


def run_discretization() -> List[Dict[str, object]]:
    rows: List[Dict[str, object]] = []
    for levels in LEVEL_SWEEP:
        exe = f"nssk_fuzzy_auth_lvl{levels}_d2_verifier"
        build_custom_nssk_real42(exe, levels, 2)
        out = run_cmd([f"./{exe}", "-ndl", "-pn", "-pr", "-m512"], SECUR, f"run_{exe}.log", check=False)
        parsed = parse_verifier(out)
        rows.append(
            {
                "levels": levels,
                "precision_decimals": 2,
                "status": parsed["status"],
                "invariant": parsed["invariant"],
                "states": parsed["states"],
                "rules": parsed["rules"],
                "runtime_s": parsed["runtime_s"],
                "state_bits": parsed["state_bits"],
            }
        )

    write_csv(
        TABLES / "nssk_ablation_discretization.csv",
        rows,
        ["levels", "precision_decimals", "status", "invariant", "states", "rules", "runtime_s", "state_bits"],
    )
    return rows


def run_precision() -> List[Dict[str, object]]:
    rows: List[Dict[str, object]] = []

    exe1 = "nssk_fuzzy_auth_prec_d2_verifier"
    build_custom_nssk_real42(exe1, 101, 2)
    out1 = run_cmd([f"./{exe1}", "-ndl", "-pn", "-pr", "-m512"], SECUR, f"run_{exe1}.log", check=False)
    p1 = parse_verifier(out1)
    rows.append(
        {
            "model": "nssk_leaky_real4_2",
            "sigma_decimals": 2,
            "status": p1["status"],
            "invariant": p1["invariant"],
            "states": p1["states"],
            "rules": p1["rules"],
            "runtime_s": p1["runtime_s"],
            "state_bits": p1["state_bits"],
        }
    )

    exe2 = "nssk_fuzzy_auth_p44_prec_d4_verifier"
    build_custom_nssk_real44(exe2, 101, 4)
    out2 = run_cmd([f"./{exe2}", "-ndl", "-pn", "-pr", "-m512"], SECUR, f"run_{exe2}.log", check=False)
    p2 = parse_verifier(out2)
    rows.append(
        {
            "model": "nssk_leaky_real4_4",
            "sigma_decimals": 4,
            "status": p2["status"],
            "invariant": p2["invariant"],
            "states": p2["states"],
            "rules": p2["rules"],
            "runtime_s": p2["runtime_s"],
            "state_bits": p2["state_bits"],
        }
    )

    write_csv(
        TABLES / "nssk_ablation_precision.csv",
        rows,
        ["model", "sigma_decimals", "status", "invariant", "states", "rules", "runtime_s", "state_bits"],
    )
    return rows


def main() -> int:
    LOGS.mkdir(parents=True, exist_ok=True)
    TABLES.mkdir(parents=True, exist_ok=True)

    run_discretization()
    run_precision()
    print("Generated NSSK ablation tables:")
    print("- artifact/tables/nssk_ablation_discretization.csv")
    print("- artifact/tables/nssk_ablation_precision.csv")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
