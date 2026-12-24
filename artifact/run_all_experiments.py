#!/usr/bin/env python3
from __future__ import annotations

import csv
import datetime as dt
import json
import os
import platform
import re
import statistics
import subprocess
import sys
from pathlib import Path
from typing import Dict, List

ROOT = Path(__file__).resolve().parents[1]
MURPHI = ROOT / "Murphi3.1"
SECUR = MURPHI / "ex" / "secur"
SRC = MURPHI / "src"
TOOLS = MURPHI / "tools"
ART = ROOT / "artifact"
LOGS = ART / "logs"
TABLES = ART / "tables"

LEVEL_SWEEP = [21, 51, 101, 200, 255]
PREC_SWEEP = [2, 4]


class CmdError(RuntimeError):
    pass


def run_cmd(cmd: List[str], cwd: Path, log_name: str, check: bool = True) -> str:
    LOGS.mkdir(parents=True, exist_ok=True)
    out_path = LOGS / log_name
    proc = subprocess.run(cmd, cwd=str(cwd), text=True, capture_output=True)
    text = proc.stdout + proc.stderr
    out_path.write_text(text, encoding="utf-8")
    if check and proc.returncode != 0:
        raise CmdError(f"Command failed ({proc.returncode}): {' '.join(cmd)}; see {out_path}")
    return text


def parse_verifier_output(text: str) -> Dict[str, object]:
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
    states = int(m.group(1)) if m else -1
    rules = int(m.group(2)) if m else -1
    runtime_s = float(m.group(3)) if m else -1.0
    state_bits = int(ms.group(1)) if ms else -1

    return {
        "status": status,
        "invariant": invariant,
        "states": states,
        "rules": rules,
        "runtime_s": runtime_s,
        "state_bits": state_bits,
    }


def aggregate_parsed_runs(model: str, runs: List[Dict[str, object]]) -> Dict[str, object]:
    if not runs:
        raise CmdError(f"No runs available to aggregate for model={model}")

    states = [int(r["states"]) for r in runs if int(r["states"]) >= 0]
    rules = [int(r["rules"]) for r in runs if int(r["rules"]) >= 0]
    runtimes = [float(r["runtime_s"]) for r in runs if float(r["runtime_s"]) >= 0.0]

    first = runs[0]
    out = {
        "model": model,
        "status": first["status"],
        "invariant": first["invariant"],
        "states": int(statistics.median(states)) if states else -1,
        "rules": int(statistics.median(rules)) if rules else -1,
        "runtime_s": round(float(statistics.median(runtimes)), 3) if runtimes else -1.0,
        "state_bits": first["state_bits"],
        "repeats": len(runs),
        "states_min": min(states) if states else -1,
        "states_max": max(states) if states else -1,
    }
    return out


def parse_fuzzy_test(text: str) -> Dict[str, object]:
    m1 = re.search(r"Leak1: entropy\s+([0-9.]+)\s+->\s+([0-9.]+),\s+support\s+(\d+)\s+->\s+(\d+)", text)
    m2 = re.search(r"Leak2: entropy\s+([0-9.]+)\s+->\s+([0-9.]+),\s+support\s+(\d+)\s+->\s+(\d+),\s+Hartley drop\(bits\)=([0-9.]+)", text)
    if not (m1 and m2):
        raise CmdError("Could not parse fuzzy test output")
    return {
        "leak1_entropy_before": float(m1.group(1)),
        "leak1_entropy_after": float(m1.group(2)),
        "leak1_support_before": int(m1.group(3)),
        "leak1_support_after": int(m1.group(4)),
        "leak2_entropy_before": float(m2.group(1)),
        "leak2_entropy_after": float(m2.group(2)),
        "leak2_support_before": int(m2.group(3)),
        "leak2_support_after": int(m2.group(4)),
        "leak2_hartley_drop_bits": float(m2.group(5)),
    }


def write_csv(path: Path, rows: List[Dict[str, object]], fieldnames: List[str]) -> None:
    path.parent.mkdir(parents=True, exist_ok=True)
    with path.open("w", newline="", encoding="utf-8") as f:
        w = csv.DictWriter(f, fieldnames=fieldnames)
        w.writeheader()
        for r in rows:
            w.writerow(r)


def collect_environment() -> None:
    env = {
        "timestamp_utc": dt.datetime.now(dt.timezone.utc).isoformat(),
        "platform": platform.platform(),
        "python": sys.version,
    }
    for name, cmd in [
        ("g++", ["g++", "--version"]),
        ("clang++", ["clang++", "--version"]),
        ("uname", ["uname", "-a"]),
    ]:
        try:
            proc = subprocess.run(cmd, text=True, capture_output=True, check=False)
            env[name] = (proc.stdout + proc.stderr).strip()
        except Exception as exc:
            env[name] = f"unavailable: {exc}"

    try:
        git_proc = subprocess.run(["git", "rev-parse", "HEAD"], cwd=str(ROOT), text=True, capture_output=True)
        env["git_commit"] = git_proc.stdout.strip() if git_proc.returncode == 0 else "N/A (not a git repository)"
    except Exception as exc:
        env["git_commit"] = f"N/A ({exc})"

    TABLES.mkdir(parents=True, exist_ok=True)
    (TABLES / "environment.json").write_text(json.dumps(env, indent=2) + "\n", encoding="utf-8")


def build_baselines() -> None:
    run_cmd(["./build_ns_fuzzy_auth_nspk.sh"], SECUR, "build_nspk.log")
    run_cmd(["./build_ns_fuzzy_auth_safe.sh"], SECUR, "build_safe.log")
    run_cmd(["./build_ns_fuzzy_auth.sh"], SECUR, "build_leaky.log")
    run_cmd(["./build_ns_fuzzy_auth_p44.sh"], SECUR, "build_leaky_p44.log")
    run_cmd(["./build_ns_fuzzy_auth_safe_fullctx.sh"], SECUR, "build_safe_fullctx.log")
    run_cmd(["./build_nssk_fuzzy_auth_safe.sh"], SECUR, "build_nssk_safe.log")
    run_cmd(["./build_nssk_fuzzy_auth.sh"], SECUR, "build_nssk_leaky.log")
    run_cmd(["./build_yahalom_fuzzy_auth_safe.sh"], SECUR, "build_yahalom_safe.log")
    run_cmd(["./build_yahalom_fuzzy_auth.sh"], SECUR, "build_yahalom_leaky.log")
    run_cmd(["./build_otway_rees_fuzzy_auth_safe.sh"], SECUR, "build_otway_rees_safe.log")
    run_cmd(["./build_otway_rees_fuzzy_auth.sh"], SECUR, "build_otway_rees_leaky.log")
    run_cmd(["./build_woolam_fuzzy_auth_safe.sh"], SECUR, "build_woolam_safe.log")
    run_cmd(["./build_woolam_fuzzy_auth.sh"], SECUR, "build_woolam_leaky.log")


def ensure_local_murphi_compiler() -> None:
    """Build the local FDY verifier from the included derived source."""
    run_cmd(["make", "fdy-verify"], SRC, "build_local_murphi_compiler.log")
    if not (SRC / "fdy-verify").exists():
        raise CmdError("Expected local verifier binary Murphi3.1/src/fdy-verify was not produced")


def run_protocol_baselines() -> List[Dict[str, object]]:
    configs = [
        ("nspk_unfixed", "./ns_fuzzy_auth_nspk_verifier"),
        ("nsl_safe", "./ns_fuzzy_auth_safe_verifier"),
        ("nsl_leaky", "./ns_fuzzy_auth_verifier"),
    ]
    rows: List[Dict[str, object]] = []
    repeats_by_model = {
        "nspk_unfixed": 1,
        "nsl_safe": 3,
        "nsl_leaky": 1,
    }
    for model, exe in configs:
        parsed_runs: List[Dict[str, object]] = []
        repeats = repeats_by_model[model]
        for i in range(repeats):
            suffix = f"_r{i+1}" if repeats > 1 else ""
            out = run_cmd([exe, "-ndl", "-pn", "-pr", "-m512"], SECUR, f"run_{model}{suffix}.log", check=False)
            parsed_runs.append(parse_verifier_output(out))

        row = aggregate_parsed_runs(model, parsed_runs)
        rows.append(row)
    write_csv(
        TABLES / "protocol_baselines.csv",
        rows,
        ["model", "status", "invariant", "states", "rules", "runtime_s", "state_bits", "repeats", "states_min", "states_max"],
    )
    return rows


def run_trace_extraction() -> List[Dict[str, object]]:
    out = run_cmd(
        ["./ns_fuzzy_auth_verifier", "-ndl", "-pn", "-tv", "-tf"],
        SECUR,
        "trace_nsl_leaky.log",
        check=False,
    )

    steps: List[Dict[str, object]] = []
    lines = out.splitlines()
    i = 0
    step_idx = 0
    rule_re = re.compile(r"^Rule\s+(.+)\s+fired\.")

    while i < len(lines):
        m = rule_re.match(lines[i].strip())
        if not m:
            i += 1
            continue

        step_idx += 1
        rule = m.group(1)
        block: List[str] = []
        j = i + 1
        while j < len(lines) and not rule_re.match(lines[j].strip()):
            block.append(lines[j])
            j += 1

        def get_value(prefix: str) -> str:
            for b in block:
                s = b.strip()
                if s.startswith(prefix):
                    return s.split(":", 1)[1].strip()
            return ""

        steps.append(
            {
                "step": step_idx,
                "rule": rule,
                "init_state": get_value("init_state"),
                "resp_state": get_value("resp_state"),
                "leak_phase": get_value("leakPhase"),
                "key_mean": get_value("leakedIniKey.mean"),
                "key_sigma": get_value("leakedIniKey.sigma"),
                "leak_one_bit": get_value("leakOneBit"),
            }
        )
        i = j

    write_csv(
        TABLES / "nsl_leaky_trace_steps.csv",
        steps,
        ["step", "rule", "init_state", "resp_state", "leak_phase", "key_mean", "key_sigma", "leak_one_bit"],
    )
    return steps


def run_nssk_family() -> List[Dict[str, object]]:
    configs = [
        ("nssk_safe", "./nssk_fuzzy_auth_safe_verifier"),
        ("nssk_leaky", "./nssk_fuzzy_auth_verifier"),
    ]
    rows: List[Dict[str, object]] = []
    for model, exe in configs:
        out = run_cmd([exe, "-ndl", "-pn", "-pr", "-m512"], SECUR, f"run_{model}.log", check=False)
        parsed = parse_verifier_output(out)
        rows.append({"model": model, **parsed})

    write_csv(
        TABLES / "nssk_family_results.csv",
        rows,
        ["model", "status", "invariant", "states", "rules", "runtime_s", "state_bits"],
    )
    return rows


def run_nssk_trace_extraction() -> List[Dict[str, object]]:
    out = run_cmd(
        ["./nssk_fuzzy_auth_verifier", "-ndl", "-pn", "-tv", "-tf", "-m512"],
        SECUR,
        "trace_nssk_leaky.log",
        check=False,
    )

    steps: List[Dict[str, object]] = []
    lines = out.splitlines()
    i = 0
    step_idx = 0
    rule_re = re.compile(r"^Rule\s+(.+)\s+fired\.")

    while i < len(lines):
        m = rule_re.match(lines[i].strip())
        if not m:
            i += 1
            continue

        step_idx += 1
        rule = m.group(1)
        block: List[str] = []
        j = i + 1
        while j < len(lines) and not rule_re.match(lines[j].strip()):
            block.append(lines[j])
            j += 1

        def get_value(prefix: str) -> str:
            for b in block:
                s = b.strip()
                if s.startswith(prefix):
                    return s.split(":", 1)[1].strip()
            return ""

        steps.append(
            {
                "step": step_idx,
                "rule": rule,
                "a_state": get_value("a_state"),
                "b_state": get_value("b_state"),
                "leak_phase": get_value("leakPhase"),
                "session_mean": get_value("leakedSession.mean"),
                "session_sigma": get_value("leakedSession.sigma"),
                "leak_one_bit": get_value("leakOneBit"),
            }
        )
        i = j

    write_csv(
        TABLES / "nssk_leaky_trace_steps.csv",
        steps,
        ["step", "rule", "a_state", "b_state", "leak_phase", "session_mean", "session_sigma", "leak_one_bit"],
    )
    return steps


def run_protocol_family_expansion() -> List[Dict[str, object]]:
    configs = [
        ("yahalom", "safe", "yahalom_safe", "./yahalom_fuzzy_auth_safe_verifier"),
        ("yahalom", "leaky", "yahalom_leaky", "./yahalom_fuzzy_auth_verifier"),
        ("otway_rees", "safe", "otway_rees_safe", "./otway_rees_fuzzy_auth_safe_verifier"),
        ("otway_rees", "leaky", "otway_rees_leaky", "./otway_rees_fuzzy_auth_verifier"),
        ("woolam", "safe", "woolam_safe", "./woolam_fuzzy_auth_safe_verifier"),
        ("woolam", "leaky", "woolam_leaky", "./woolam_fuzzy_auth_verifier"),
    ]
    rows: List[Dict[str, object]] = []
    for family, variant, model, exe in configs:
        out = run_cmd([exe, "-ndl", "-pn", "-pr", "-m512"], SECUR, f"run_{model}.log", check=False)
        parsed = parse_verifier_output(out)
        rows.append(
            {
                "family": family,
                "variant": variant,
                "model": model,
                **parsed,
            }
        )

    write_csv(
        TABLES / "protocol_family_expansion.csv",
        rows,
        ["family", "variant", "model", "status", "invariant", "states", "rules", "runtime_s", "state_bits"],
    )
    return rows


def run_protocol_family_leaky_traces() -> List[Dict[str, object]]:
    configs = [
        ("yahalom_leaky", "./yahalom_fuzzy_auth_verifier"),
        ("otway_rees_leaky", "./otway_rees_fuzzy_auth_verifier"),
        ("woolam_leaky", "./woolam_fuzzy_auth_verifier"),
    ]

    summary_rows: List[Dict[str, object]] = []
    all_steps: List[Dict[str, object]] = []
    rule_re = re.compile(r"^Rule\s+(.+)\s+fired\.")

    for model, exe in configs:
        out = run_cmd([exe, "-ndl", "-pn", "-tv", "-tf", "-m512"], SECUR, f"trace_{model}.log", check=False)
        parsed = parse_verifier_output(out)

        rule_steps: List[str] = []
        for line in out.splitlines():
            m = rule_re.match(line.strip())
            if m:
                rule_steps.append(m.group(1))

        for i, rule_name in enumerate(rule_steps, start=1):
            all_steps.append({"model": model, "step": i, "rule": rule_name})

        summary_rows.append(
            {
                "model": model,
                "status": parsed["status"],
                "invariant": parsed["invariant"],
                "trace_steps": len(rule_steps),
                "first_rule": rule_steps[0] if rule_steps else "",
                "last_rule": rule_steps[-1] if rule_steps else "",
            }
        )

    write_csv(
        TABLES / "protocol_family_leaky_trace_summary.csv",
        summary_rows,
        ["model", "status", "invariant", "trace_steps", "first_rule", "last_rule"],
    )
    write_csv(
        TABLES / "protocol_family_leaky_trace_steps.csv",
        all_steps,
        ["model", "step", "rule"],
    )
    return summary_rows


def compile_custom_leaky(exe_name: str, level: int, sigma_decimals: int, driver_cpp: str) -> None:
    run_cmd(["./mu", "../ex/secur/ns_fuzzy_auth.m"], SRC, f"mu_ns_fuzzy_auth_{exe_name}.log")
    cmd = [
        "g++", "-std=c++11", "-O2",
        f"-DFDY_MEMBERSHIP_LEVELS={level}",
        f"-DFDY_SIGMA_DECIMALS={sigma_decimals}",
        f"ex/secur/{driver_cpp}",
        "fuzzy/fuzzy_number.cpp",
        "fuzzy/fuzzy_ops.cpp",
        "-Iinclude",
        "-o", f"ex/secur/{exe_name}",
    ]
    run_cmd(cmd, MURPHI, f"build_{exe_name}.log")


def compile_custom_leaky_p44(exe_name: str, level: int, sigma_decimals: int) -> None:
    run_cmd(["./mu", "../ex/secur/ns_fuzzy_auth_p44.m"], SRC, f"mu_ns_fuzzy_auth_p44_{exe_name}.log")
    cmd = [
        "g++", "-std=c++11", "-O2",
        f"-DFDY_MEMBERSHIP_LEVELS={level}",
        f"-DFDY_SIGMA_DECIMALS={sigma_decimals}",
        "ex/secur/ns_fuzzy_auth_p44_driver.cpp",
        "fuzzy/fuzzy_number.cpp",
        "fuzzy/fuzzy_ops.cpp",
        "-Iinclude",
        "-o", f"ex/secur/{exe_name}",
    ]
    run_cmd(cmd, MURPHI, f"build_{exe_name}.log")


def compile_custom_nssk_leaky(exe_name: str, level: int, sigma_decimals: int) -> None:
    run_cmd(["./mu", "../ex/secur/nssk_fuzzy_auth.m"], SRC, f"mu_nssk_fuzzy_auth_{exe_name}.log")
    cmd = [
        "g++", "-std=c++11", "-O2",
        f"-DFDY_MEMBERSHIP_LEVELS={level}",
        f"-DFDY_SIGMA_DECIMALS={sigma_decimals}",
        "ex/secur/nssk_fuzzy_auth_driver.cpp",
        "fuzzy/fuzzy_number.cpp",
        "fuzzy/fuzzy_ops.cpp",
        "-Iinclude",
        "-o", f"ex/secur/{exe_name}",
    ]
    run_cmd(cmd, MURPHI, f"build_{exe_name}.log")


def compile_custom_nssk_leaky_p44(exe_name: str, level: int, sigma_decimals: int) -> None:
    run_cmd(["./mu", "../ex/secur/nssk_fuzzy_auth_p44.m"], SRC, f"mu_nssk_fuzzy_auth_p44_{exe_name}.log")
    cmd = [
        "g++", "-std=c++11", "-O2",
        f"-DFDY_MEMBERSHIP_LEVELS={level}",
        f"-DFDY_SIGMA_DECIMALS={sigma_decimals}",
        "ex/secur/nssk_fuzzy_auth_p44_driver.cpp",
        "fuzzy/fuzzy_number.cpp",
        "fuzzy/fuzzy_ops.cpp",
        "-Iinclude",
        "-o", f"ex/secur/{exe_name}",
    ]
    run_cmd(cmd, MURPHI, f"build_{exe_name}.log")


def compile_custom_family_leaky(
    *,
    family: str,
    model_m: str,
    driver_cpp: str,
    exe_name: str,
    level: int,
    sigma_decimals: int,
) -> None:
    run_cmd(["./mu", f"../ex/secur/{model_m}"], SRC, f"mu_{family}_{exe_name}.log")
    cmd = [
        "g++", "-std=c++11", "-O2",
        f"-DFDY_MEMBERSHIP_LEVELS={level}",
        f"-DFDY_SIGMA_DECIMALS={sigma_decimals}",
        f"ex/secur/{driver_cpp}",
        "fuzzy/fuzzy_number.cpp",
        "fuzzy/fuzzy_ops.cpp",
        "-Iinclude",
        "-o", f"ex/secur/{exe_name}",
    ]
    run_cmd(cmd, MURPHI, f"build_{exe_name}.log")


def compile_fuzzy_test(exe_name: str, level: int, sigma_decimals: int) -> None:
    cmd = [
        "g++", "-std=c++11", "-O2",
        f"-DFDY_MEMBERSHIP_LEVELS={level}",
        f"-DFDY_SIGMA_DECIMALS={sigma_decimals}",
        "fuzzy/fuzzy_number.cpp",
        "fuzzy/fuzzy_ops.cpp",
        "fuzzy/test_fuzzy.cpp",
        "-o", f"fuzzy/{exe_name}",
    ]
    run_cmd(cmd, MURPHI, f"build_{exe_name}.log")


def compile_fuzzy_boundary_sweep(exe_name: str, level: int, sigma_decimals: int) -> None:
    cmd = [
        "g++", "-std=c++11", "-O2",
        f"-DFDY_MEMBERSHIP_LEVELS={level}",
        f"-DFDY_SIGMA_DECIMALS={sigma_decimals}",
        "fuzzy/fuzzy_number.cpp",
        "fuzzy/fuzzy_ops.cpp",
        "fuzzy/sweep_leak_boundary.cpp",
        "-o", f"fuzzy/{exe_name}",
    ]
    run_cmd(cmd, MURPHI, f"build_{exe_name}.log")


def run_leak_boundary_sensitivity() -> List[Dict[str, object]]:
    exe = "sweep_leak_boundary_lvl101_d2"
    compile_fuzzy_boundary_sweep(exe, 101, 2)
    out = run_cmd([f"./{exe}"], MURPHI / "fuzzy", f"run_{exe}.log")

    rows: List[Dict[str, object]] = []
    reader = csv.DictReader(out.splitlines())
    for r in reader:
        rows.append(
            {
                "noise_sigma": float(r["noise_sigma"]),
                "leak1_support": int(r["leak1_support"]),
                "leak2_support": int(r["leak2_support"]),
                "leak2_entropy_after": float(r["leak2_entropy_after"]),
                "hartley_drop_bits": float(r["hartley_drop_bits"]),
                "one_bit_policy": int(r["one_bit_policy"]),
                "th_ge_0_5": int(r["th_ge_0_5"]),
                "th_ge_1_0": int(r["th_ge_1_0"]),
                "th_ge_1_5": int(r["th_ge_1_5"]),
                "th_ge_2_0": int(r["th_ge_2_0"]),
            }
        )

    write_csv(
        TABLES / "leak_boundary_sensitivity.csv",
        rows,
        [
            "noise_sigma",
            "leak1_support",
            "leak2_support",
            "leak2_entropy_after",
            "hartley_drop_bits",
            "one_bit_policy",
            "th_ge_0_5",
            "th_ge_1_0",
            "th_ge_1_5",
            "th_ge_2_0",
        ],
    )
    return rows


def run_discretization_ablation() -> List[Dict[str, object]]:
    rows: List[Dict[str, object]] = []
    for level in LEVEL_SWEEP:
        exe = f"ns_fuzzy_auth_lvl{level}_d2_verifier"
        compile_custom_leaky(exe, level, 2, "ns_fuzzy_auth_driver.cpp")
        out = run_cmd([f"./{exe}", "-ndl", "-pn", "-pr"], SECUR, f"run_{exe}.log", check=False)
        parsed = parse_verifier_output(out)

        tf = f"test_fuzzy_lvl{level}_d2"
        compile_fuzzy_test(tf, level, 2)
        tout = run_cmd([f"./{tf}"], MURPHI / "fuzzy", f"run_{tf}.log")
        tparsed = parse_fuzzy_test(tout)

        rows.append(
            {
                "levels": level,
                "precision_decimals": 2,
                "status": parsed["status"],
                "invariant": parsed["invariant"],
                "states": parsed["states"],
                "rules": parsed["rules"],
                "runtime_s": parsed["runtime_s"],
                "leak2_hartley_drop_bits": tparsed["leak2_hartley_drop_bits"],
                "leak2_entropy_after": tparsed["leak2_entropy_after"],
                "leak2_support_after": tparsed["leak2_support_after"],
            }
        )

    write_csv(
        TABLES / "ablation_discretization.csv",
        rows,
        [
            "levels",
            "precision_decimals",
            "status",
            "invariant",
            "states",
            "rules",
            "runtime_s",
            "leak2_hartley_drop_bits",
            "leak2_entropy_after",
            "leak2_support_after",
        ],
    )
    return rows


def run_precision_ablation() -> List[Dict[str, object]]:
    rows: List[Dict[str, object]] = []

    for d in PREC_SWEEP:
        if d == 2:
            exe = "ns_fuzzy_auth_prec_d2_verifier"
            compile_custom_leaky(exe, 101, d, "ns_fuzzy_auth_driver.cpp")
        else:
            exe = "ns_fuzzy_auth_p44_prec_d4_verifier"
            compile_custom_leaky_p44(exe, 101, d)

        out = run_cmd([f"./{exe}", "-ndl", "-pn", "-pr"], SECUR, f"run_{exe}.log", check=False)
        parsed = parse_verifier_output(out)

        tf = f"test_fuzzy_lvl101_d{d}"
        compile_fuzzy_test(tf, 101, d)
        tout = run_cmd([f"./{tf}"], MURPHI / "fuzzy", f"run_{tf}.log")
        tparsed = parse_fuzzy_test(tout)

        rows.append(
            {
                "sigma_decimals": d,
                "model": "nsl_leaky_real4_2" if d == 2 else "nsl_leaky_real4_4",
                "status": parsed["status"],
                "invariant": parsed["invariant"],
                "states": parsed["states"],
                "rules": parsed["rules"],
                "runtime_s": parsed["runtime_s"],
                "leak2_hartley_drop_bits": tparsed["leak2_hartley_drop_bits"],
                "leak2_entropy_after": tparsed["leak2_entropy_after"],
                "leak2_support_after": tparsed["leak2_support_after"],
            }
        )

    write_csv(
        TABLES / "ablation_precision.csv",
        rows,
        [
            "sigma_decimals",
            "model",
            "status",
            "invariant",
            "states",
            "rules",
            "runtime_s",
            "leak2_hartley_drop_bits",
            "leak2_entropy_after",
            "leak2_support_after",
        ],
    )
    return rows


def run_nssk_discretization_ablation() -> List[Dict[str, object]]:
    rows: List[Dict[str, object]] = []
    for level in LEVEL_SWEEP:
        exe = f"nssk_fuzzy_auth_lvl{level}_d2_verifier"
        compile_custom_nssk_leaky(exe, level, 2)
        out = run_cmd([f"./{exe}", "-ndl", "-pn", "-pr", "-m512"], SECUR, f"run_{exe}.log", check=False)
        parsed = parse_verifier_output(out)

        rows.append(
            {
                "levels": level,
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


def run_nssk_precision_ablation() -> List[Dict[str, object]]:
    rows: List[Dict[str, object]] = []

    exe1 = "nssk_fuzzy_auth_prec_d2_verifier"
    compile_custom_nssk_leaky(exe1, 101, 2)
    out1 = run_cmd([f"./{exe1}", "-ndl", "-pn", "-pr", "-m512"], SECUR, f"run_{exe1}.log", check=False)
    p1 = parse_verifier_output(out1)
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
    compile_custom_nssk_leaky_p44(exe2, 101, 4)
    out2 = run_cmd([f"./{exe2}", "-ndl", "-pn", "-pr", "-m512"], SECUR, f"run_{exe2}.log", check=False)
    p2 = parse_verifier_output(out2)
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


def run_family_discretization_ablation() -> List[Dict[str, object]]:
    families = [
        ("yahalom", "yahalom_fuzzy_auth.m", "yahalom_fuzzy_auth_driver.cpp"),
        ("otway_rees", "otway_rees_fuzzy_auth.m", "otway_rees_fuzzy_auth_driver.cpp"),
        ("woolam", "woolam_fuzzy_auth.m", "woolam_fuzzy_auth_driver.cpp"),
    ]
    rows: List[Dict[str, object]] = []
    for family, model_m, driver_cpp in families:
        for level in LEVEL_SWEEP:
            exe = f"{family}_fuzzy_auth_lvl{level}_d2_verifier"
            compile_custom_family_leaky(
                family=family,
                model_m=model_m,
                driver_cpp=driver_cpp,
                exe_name=exe,
                level=level,
                sigma_decimals=2,
            )
            out = run_cmd([f"./{exe}", "-ndl", "-pn", "-pr", "-m512"], SECUR, f"run_{exe}.log", check=False)
            parsed = parse_verifier_output(out)
            rows.append(
                {
                    "family": family,
                    "levels": level,
                    "sigma_decimals": 2,
                    "status": parsed["status"],
                    "invariant": parsed["invariant"],
                    "states": parsed["states"],
                    "rules": parsed["rules"],
                    "runtime_s": parsed["runtime_s"],
                    "state_bits": parsed["state_bits"],
                }
            )

    write_csv(
        TABLES / "family_ablation_discretization.csv",
        rows,
        ["family", "levels", "sigma_decimals", "status", "invariant", "states", "rules", "runtime_s", "state_bits"],
    )
    return rows


def run_family_sigma_ablation() -> List[Dict[str, object]]:
    families = [
        ("yahalom", "yahalom_fuzzy_auth.m", "yahalom_fuzzy_auth_driver.cpp"),
        ("otway_rees", "otway_rees_fuzzy_auth.m", "otway_rees_fuzzy_auth_driver.cpp"),
        ("woolam", "woolam_fuzzy_auth.m", "woolam_fuzzy_auth_driver.cpp"),
    ]
    rows: List[Dict[str, object]] = []
    for family, model_m, driver_cpp in families:
        for d in PREC_SWEEP:
            exe = f"{family}_fuzzy_auth_prec_d{d}_verifier"
            compile_custom_family_leaky(
                family=family,
                model_m=model_m,
                driver_cpp=driver_cpp,
                exe_name=exe,
                level=101,
                sigma_decimals=d,
            )
            out = run_cmd([f"./{exe}", "-ndl", "-pn", "-pr", "-m512"], SECUR, f"run_{exe}.log", check=False)
            parsed = parse_verifier_output(out)
            rows.append(
                {
                    "family": family,
                    "sigma_decimals": d,
                    "status": parsed["status"],
                    "invariant": parsed["invariant"],
                    "states": parsed["states"],
                    "rules": parsed["rules"],
                    "runtime_s": parsed["runtime_s"],
                    "state_bits": parsed["state_bits"],
                }
            )

    write_csv(
        TABLES / "family_ablation_sigma.csv",
        rows,
        ["family", "sigma_decimals", "status", "invariant", "states", "rules", "runtime_s", "state_bits"],
    )
    return rows


def run_safe_repeatability() -> List[Dict[str, object]]:
    configs = [
        ("nsl_safe", "./ns_fuzzy_auth_safe_verifier"),
        ("nssk_safe", "./nssk_fuzzy_auth_safe_verifier"),
        ("yahalom_safe", "./yahalom_fuzzy_auth_safe_verifier"),
        ("otway_rees_safe", "./otway_rees_fuzzy_auth_safe_verifier"),
        ("woolam_safe", "./woolam_fuzzy_auth_safe_verifier"),
    ]
    rows: List[Dict[str, object]] = []
    for model, exe in configs:
        parsed_runs: List[Dict[str, object]] = []
        for i in range(3):
            out = run_cmd([exe, "-ndl", "-pn", "-pr", "-m512"], SECUR, f"run_{model}_repeat_r{i+1}.log", check=False)
            parsed_runs.append(parse_verifier_output(out))
        agg = aggregate_parsed_runs(model, parsed_runs)
        rows.append(
            {
                "model": model,
                "status": agg["status"],
                "states_median": agg["states"],
                "states_min": agg["states_min"],
                "states_max": agg["states_max"],
                "rules_median": agg["rules"],
                "runtime_s_median": agg["runtime_s"],
                "state_bits": agg["state_bits"],
                "repeats": agg["repeats"],
            }
        )

    write_csv(
        TABLES / "safe_repeatability.csv",
        rows,
        ["model", "status", "states_median", "states_min", "states_max", "rules_median", "runtime_s_median", "state_bits", "repeats"],
    )
    return rows


def run_reduct_and_pruning_tradeoff() -> Dict[str, object]:
    run_cmd(
        [
            "python3",
            "build_nsl_dependency_matrix.py",
            "--model",
            str(SECUR / "ns_fuzzy_auth_safe_fullctx.m"),
            "--output",
            str(TOOLS / "nsl_dependency.csv"),
        ],
        TOOLS,
        "build_nsl_dependency_matrix.log",
    )

    out = run_cmd(
        [
            "python3",
            "reduct_concept_lattice.py",
            "--input",
            "nsl_dependency.csv",
            "--output",
            str(TABLES / "nsl_dependency_reduct.json"),
        ],
        TOOLS,
        "run_reduct_nsl_dependency.log",
    )
    reduct = json.loads((TABLES / "nsl_dependency_reduct.json").read_text(encoding="utf-8"))

    safe_runs: List[Dict[str, object]] = []
    full_runs: List[Dict[str, object]] = []
    for i in range(3):
        safe_out = run_cmd(
            ["./ns_fuzzy_auth_safe_verifier", "-ndl", "-pn", "-pr", "-m512"],
            SECUR,
            f"run_nsl_safe_pruned_for_reduction_r{i+1}.log",
            check=False,
        )
        full_out = run_cmd(
            ["./ns_fuzzy_auth_safe_fullctx_verifier", "-ndl", "-pn", "-pr", "-m512"],
            SECUR,
            f"run_nsl_safe_fullctx_r{i+1}.log",
            check=False,
        )
        safe_runs.append(parse_verifier_output(safe_out))
        full_runs.append(parse_verifier_output(full_out))

    safe = aggregate_parsed_runs("nsl_safe", safe_runs)
    full = aggregate_parsed_runs("nsl_safe_fullctx", full_runs)

    attrs_total = len(reduct["variables"])
    attrs_reduct = min((len(r) for r in reduct["reducts"]), default=attrs_total)
    redundant_attrs = len(reduct.get("redundant_variables", []))

    state_reduction_pct = 0.0
    if full["states"] > 0 and safe["states"] >= 0:
        state_reduction_pct = 100.0 * (full["states"] - safe["states"]) / full["states"]

    row = {
        "context_attributes_total": attrs_total,
        "minimum_reduct_size": attrs_reduct,
        "redundant_attributes_pruned": redundant_attrs,
        "num_reducts": int(reduct.get("num_reducts", 0)),
        "core_attributes": "|".join(reduct.get("core_attributes", [])),
        "context_reduction_pct": round(100.0 * redundant_attrs / attrs_total, 2) if attrs_total else 0.0,
        "full_model": "nsl_safe_fullctx",
        "full_states": full["states"],
        "full_rules": full["rules"],
        "full_runtime_s": full["runtime_s"],
        "full_states_min": full["states_min"],
        "full_states_max": full["states_max"],
        "pruned_model": "nsl_safe",
        "pruned_states": safe["states"],
        "pruned_rules": safe["rules"],
        "pruned_runtime_s": safe["runtime_s"],
        "pruned_states_min": safe["states_min"],
        "pruned_states_max": safe["states_max"],
        "repeats": 3,
        "state_reduction_pct": round(state_reduction_pct, 2),
    }

    write_csv(
        TABLES / "state_explosion_tradeoff.csv",
        [row],
        [
            "context_attributes_total",
            "minimum_reduct_size",
            "redundant_attributes_pruned",
            "num_reducts",
            "core_attributes",
            "context_reduction_pct",
            "full_model",
            "full_states",
            "full_rules",
            "full_runtime_s",
            "full_states_min",
            "full_states_max",
            "pruned_model",
            "pruned_states",
            "pruned_rules",
            "pruned_runtime_s",
            "pruned_states_min",
            "pruned_states_max",
            "repeats",
            "state_reduction_pct",
        ],
    )

    # Keep the raw reducer stdout for audit.
    (LOGS / "run_reduct_nsl_dependency_stdout.json").write_text(out, encoding="utf-8")
    return row


def write_summary_json(
    baselines: List[Dict[str, object]],
    nssk_baselines: List[Dict[str, object]],
    family_expansion: List[Dict[str, object]],
    family_trace_summary: List[Dict[str, object]],
    safe_repeatability: List[Dict[str, object]],
    family_levels: List[Dict[str, object]],
    family_sigma: List[Dict[str, object]],
    levels: List[Dict[str, object]],
    precision: List[Dict[str, object]],
    nssk_levels: List[Dict[str, object]],
    nssk_precision: List[Dict[str, object]],
    boundary_sensitivity: List[Dict[str, object]],
    trace_steps: List[Dict[str, object]],
    nssk_trace_steps: List[Dict[str, object]],
    tradeoff: Dict[str, object],
) -> None:
    payload = {
        "generated_at_utc": dt.datetime.now(dt.timezone.utc).isoformat(),
        "baselines": baselines,
        "nssk_baselines": nssk_baselines,
        "family_expansion": family_expansion,
        "family_leaky_trace_summary": family_trace_summary,
        "safe_repeatability": safe_repeatability,
        "family_ablation_discretization": family_levels,
        "family_ablation_sigma": family_sigma,
        "ablation_discretization": levels,
        "ablation_precision": precision,
        "nssk_ablation_discretization": nssk_levels,
        "nssk_ablation_precision": nssk_precision,
        "leak_boundary_sensitivity": boundary_sensitivity,
        "trace_step_count": len(trace_steps),
        "trace_first_10_steps": trace_steps[:10],
        "nssk_trace_step_count": len(nssk_trace_steps),
        "nssk_trace_first_10_steps": nssk_trace_steps[:10],
        "state_explosion_tradeoff": tradeoff,
    }
    (TABLES / "summary.json").write_text(json.dumps(payload, indent=2) + "\n", encoding="utf-8")


def write_command_map() -> None:
    rows = [
        {
            "artifact": "protocol_baselines.csv",
            "primary_command": "./ns_fuzzy_auth_nspk_verifier -ndl -pn -pr -m512; ./ns_fuzzy_auth_safe_verifier -ndl -pn -pr -m512 (x3, median); ./ns_fuzzy_auth_verifier -ndl -pn -pr -m512",
        },
        {
            "artifact": "ablation_discretization.csv",
            "primary_command": "custom g++ builds with -DFDY_MEMBERSHIP_LEVELS in {21,51,101,200,255}; run verifier + fuzzy/test_fuzzy",
        },
        {
            "artifact": "ablation_precision.csv",
            "primary_command": "custom g++ builds with -DFDY_SIGMA_DECIMALS in {2,4}; run ns_fuzzy_auth(.m) and ns_fuzzy_auth_p44.m + fuzzy/test_fuzzy",
        },
        {
            "artifact": "leak_boundary_sensitivity.csv",
            "primary_command": "custom g++ build of fuzzy/sweep_leak_boundary.cpp (levels=101, sigma decimals=2); run binary to sweep second-leak noise and threshold outcomes",
        },
        {
            "artifact": "nsl_leaky_trace_steps.csv",
            "primary_command": "./ns_fuzzy_auth_verifier -ndl -pn -tv -tf",
        },
        {
            "artifact": "nssk_family_results.csv",
            "primary_command": "./nssk_fuzzy_auth_safe_verifier -ndl -pn -pr -m512; ./nssk_fuzzy_auth_verifier -ndl -pn -pr -m512",
        },
        {
            "artifact": "protocol_family_expansion.csv",
            "primary_command": "./yahalom_fuzzy_auth_safe_verifier -ndl -pn -pr -m512; ./yahalom_fuzzy_auth_verifier -ndl -pn -pr -m512; ./otway_rees_fuzzy_auth_safe_verifier -ndl -pn -pr -m512; ./otway_rees_fuzzy_auth_verifier -ndl -pn -pr -m512; ./woolam_fuzzy_auth_safe_verifier -ndl -pn -pr -m512; ./woolam_fuzzy_auth_verifier -ndl -pn -pr -m512",
        },
        {
            "artifact": "protocol_family_leaky_trace_summary.csv",
            "primary_command": "./yahalom_fuzzy_auth_verifier -ndl -pn -tv -tf -m512; ./otway_rees_fuzzy_auth_verifier -ndl -pn -tv -tf -m512; ./woolam_fuzzy_auth_verifier -ndl -pn -tv -tf -m512",
        },
        {
            "artifact": "protocol_family_leaky_trace_steps.csv",
            "primary_command": "./yahalom_fuzzy_auth_verifier -ndl -pn -tv -tf -m512; ./otway_rees_fuzzy_auth_verifier -ndl -pn -tv -tf -m512; ./woolam_fuzzy_auth_verifier -ndl -pn -tv -tf -m512",
        },
        {
            "artifact": "family_ablation_discretization.csv",
            "primary_command": "custom g++ builds for yahalom/otway_rees/woolam with -DFDY_MEMBERSHIP_LEVELS in {21,51,101,200,255}; run leaky verifiers",
        },
        {
            "artifact": "family_ablation_sigma.csv",
            "primary_command": "custom g++ builds for yahalom/otway_rees/woolam with -DFDY_SIGMA_DECIMALS in {2,4}; run leaky verifiers",
        },
        {
            "artifact": "safe_repeatability.csv",
            "primary_command": "run safe verifiers (nsl/nssk/yahalom/otway_rees/woolam) 3 times each with -ndl -pn -pr -m512",
        },
        {
            "artifact": "nssk_ablation_discretization.csv",
            "primary_command": "custom g++ builds with -DFDY_MEMBERSHIP_LEVELS in {21,51,101,200,255}; run nssk_fuzzy_auth.m verifier",
        },
        {
            "artifact": "nssk_ablation_precision.csv",
            "primary_command": "custom g++ builds with -DFDY_SIGMA_DECIMALS in {2,4}; run nssk_fuzzy_auth.m and nssk_fuzzy_auth_p44.m verifiers",
        },
        {
            "artifact": "nssk_leaky_trace_steps.csv",
            "primary_command": "./nssk_fuzzy_auth_verifier -ndl -pn -tv -tf -m512",
        },
        {
            "artifact": "state_explosion_tradeoff.csv",
            "primary_command": "./ns_fuzzy_auth_safe_verifier -ndl -pn -pr -m512 (x3) and ./ns_fuzzy_auth_safe_fullctx_verifier -ndl -pn -pr -m512 (x3)",
        },
        {
            "artifact": "nsl_dependency_reduct.json",
            "primary_command": "python3 tools/build_nsl_dependency_matrix.py --model ex/secur/ns_fuzzy_auth_safe_fullctx.m --output tools/nsl_dependency.csv; python3 tools/reduct_concept_lattice.py --input tools/nsl_dependency.csv --output artifact/tables/nsl_dependency_reduct.json",
        },
        {
            "artifact": "protocol_boundary_noise_sweep.csv",
            "primary_command": "python3 artifact/run_protocol_boundary_sweep.py",
        },
        {
            "artifact": "protocol_boundary_repeatability.csv",
            "primary_command": "python3 artifact/run_protocol_boundary_sweep.py",
        },
        {
            "artifact": "nsl_queue_ratio_sensitivity.csv",
            "primary_command": "python3 artifact/run_protocol_boundary_sweep.py",
        },
    ]
    write_csv(TABLES / "command_map.csv", rows, ["artifact", "primary_command"])


def write_readme() -> None:
    content = """# Artifact Reproduction

Single-command reproduction:

```bash
./artifact/run_all.sh
```

This pipeline first builds the local Murphi compiler from included source
(`Murphi3.1/src`, target `mu`) and then executes all model/fuzzy experiments.

Outputs:
- `artifact/logs/*`: raw build/run logs.
- `artifact/tables/protocol_baselines.csv`: NSPK/NSL safe/leaky baseline results.
- `artifact/tables/ablation_discretization.csv`: levels sweep (21,51,101,200,255).
- `artifact/tables/ablation_precision.csv`: precision sweep (sigma decimals 2 vs 4; includes real(4,4) model run).
- `artifact/tables/leak_boundary_sensitivity.csv`: fuzzy-core sensitivity sweep of second-leak noise vs Hartley-threshold outcomes.
- `artifact/tables/nsl_leaky_trace_steps.csv`: extracted rule-by-rule error trace with fuzzy state fields.
- `artifact/tables/nssk_family_results.csv`: NSSK safe vs leaky protocol outcomes.
- `artifact/tables/protocol_family_expansion.csv`: Yahalom/Otway-Rees/Woo-Lam safe vs leaky outcomes.
- `artifact/tables/protocol_family_leaky_trace_summary.csv`: leaky-family failing trace summary.
- `artifact/tables/protocol_family_leaky_trace_steps.csv`: extracted rule sequences for leaky-family traces.
- `artifact/tables/family_ablation_discretization.csv`: family-level levels sweep (21,51,101,200,255) on leaky variants.
- `artifact/tables/family_ablation_sigma.csv`: family-level sigma-decimal sweep (2,4) on leaky variants.
- `artifact/tables/safe_repeatability.csv`: 3-run median/min/max repeatability on safe variants.
- `artifact/tables/nssk_ablation_discretization.csv`: NSSK levels sweep (21,51,101,200,255).
- `artifact/tables/nssk_ablation_precision.csv`: NSSK precision sweep (real(4,2) vs real(4,4)).
- `artifact/tables/nssk_leaky_trace_steps.csv`: extracted NSSK leakage-driven attack trace.
- `artifact/tables/state_explosion_tradeoff.csv`: full-context vs pruned context state-space comparison.
- `artifact/tables/nsl_dependency_reduct.json`: exact reduct output on NSL-derived dependency matrix.
- `artifact/tables/protocol_boundary_noise_sweep.csv`: NSL/NSSK protocol-level boundary sweep (dedicated boundary script).
- `artifact/tables/protocol_boundary_repeatability.csv`: NSL/NSSK boundary repeatability at selected noise points.
- `artifact/tables/nsl_queue_ratio_sensitivity.csv`: NSL boundary sensitivity to Murphi queue ratio.
- `artifact/tables/environment.json`: machine/toolchain metadata.
- `artifact/tables/command_map.csv`: table-cell-to-command mapping.
"""
    (ART / "README.md").write_text(content, encoding="utf-8")


def main() -> int:
    LOGS.mkdir(parents=True, exist_ok=True)
    TABLES.mkdir(parents=True, exist_ok=True)

    ensure_local_murphi_compiler()
    collect_environment()
    build_baselines()
    baselines = run_protocol_baselines()
    nssk_baselines = run_nssk_family()
    family_expansion = run_protocol_family_expansion()
    family_trace_summary = run_protocol_family_leaky_traces()
    safe_repeatability = run_safe_repeatability()
    family_levels = run_family_discretization_ablation()
    family_sigma = run_family_sigma_ablation()
    trace_steps = run_trace_extraction()
    nssk_trace_steps = run_nssk_trace_extraction()
    levels = run_discretization_ablation()
    precision = run_precision_ablation()
    boundary_sensitivity = run_leak_boundary_sensitivity()
    nssk_levels = run_nssk_discretization_ablation()
    nssk_precision = run_nssk_precision_ablation()
    tradeoff = run_reduct_and_pruning_tradeoff()

    write_command_map()
    write_summary_json(
        baselines,
        nssk_baselines,
        family_expansion,
        family_trace_summary,
        safe_repeatability,
        family_levels,
        family_sigma,
        levels,
        precision,
        nssk_levels,
        nssk_precision,
        boundary_sensitivity,
        trace_steps,
        nssk_trace_steps,
        tradeoff,
    )
    write_readme()

    print("Experiment pipeline completed. See artifact/tables/summary.json")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
