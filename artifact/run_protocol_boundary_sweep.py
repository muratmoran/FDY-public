#!/usr/bin/env python3
from __future__ import annotations

import csv
import re
import statistics
import subprocess
from pathlib import Path
from typing import Dict, List

ROOT = Path(__file__).resolve().parents[1]
MURPHI = ROOT / "Murphi3.1"
SECUR = MURPHI / "ex" / "secur"
INCLUDE = MURPHI / "include"
ART = ROOT / "artifact"
LOGS = ART / "logs"
TABLES = ART / "tables"

SWEEP_NOISES = [15, 20, 21, 22, 24, 25, 26, 30]
REPEAT_NOISES = [20, 25]
REPEAT_COUNT = 10
QUEUE_RATIO = "0.20"
RATIO_SWEEP = ["0.10", "0.20", "0.30", "0.40", "0.50"]
RATIO_SWEEP_NOISE = 25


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
    if "Too many active states." in text:
        status = "resource_exhausted"

    ms = re.search(r"size of each state is\s+(\d+)\s+bits", text)
    mq = re.search(r"Capacity in queue .*?:\s+(\d+)\s+states", text)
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
        "queue_capacity_states": int(mq.group(1)) if mq else -1,
    }


def patch_fine_noise(model_path: Path, original_text: str, fine_noise: int) -> None:
    needle = "129, 5,"
    if needle not in original_text:
        raise CmdError(f"Could not find fine leak pattern '{needle}' in {model_path}")
    patched = original_text.replace(needle, f"129, {fine_noise},")
    model_path.write_text(patched, encoding="utf-8")


def patch_queue_ratio(prolog_path: Path, original_text: str, ratio: str) -> None:
    patched, n = re.subn(
        r"(#define\s+gPercentActiveStates\s+)([0-9.]+)",
        rf"\g<1>{ratio}",
        original_text,
        count=1,
    )
    if n != 1:
        raise CmdError(f"Could not patch gPercentActiveStates in {prolog_path}")
    prolog_path.write_text(patched, encoding="utf-8")


def write_csv(path: Path, rows: List[Dict[str, object]], fieldnames: List[str]) -> None:
    path.parent.mkdir(parents=True, exist_ok=True)
    with path.open("w", newline="", encoding="utf-8") as f:
        w = csv.DictWriter(f, fieldnames=fieldnames)
        w.writeheader()
        for r in rows:
            w.writerow(r)


def run_model_sweep(
    *,
    model_name: str,
    model_file: str,
    build_script: str,
    verifier_exe: str,
) -> Dict[str, List[Dict[str, object]]]:
    model_path = SECUR / model_file
    original_text = model_path.read_text(encoding="utf-8")
    prolog_path = INCLUDE / "mu_prolog.inc"
    original_prolog = prolog_path.read_text(encoding="utf-8")

    sweep_rows: List[Dict[str, object]] = []
    repeat_rows: List[Dict[str, object]] = []

    try:
        patch_queue_ratio(prolog_path, original_prolog, QUEUE_RATIO)

        for noise in SWEEP_NOISES:
            patch_fine_noise(model_path, original_text, noise)
            run_cmd([f"./{build_script}"], SECUR, f"boundary_build_{model_name}_noise{noise}.log")
            out = run_cmd(
                [f"./{verifier_exe}", "-ndl", "-pn", "-pr", "-m512"],
                SECUR,
                f"boundary_run_{model_name}_noise{noise}.log",
                check=False,
            )
            parsed = parse_verifier_output(out)
            sweep_rows.append(
                {
                    "model": model_name,
                    "fine_noise": noise,
                    **parsed,
                }
            )

        for noise in REPEAT_NOISES:
            patch_fine_noise(model_path, original_text, noise)
            run_cmd([f"./{build_script}"], SECUR, f"boundary_build_{model_name}_noise{noise}_repeat.log")

            parsed_runs: List[Dict[str, object]] = []
            for i in range(REPEAT_COUNT):
                out = run_cmd(
                    [f"./{verifier_exe}", "-ndl", "-pn", "-pr", "-m512"],
                    SECUR,
                    f"boundary_run_{model_name}_noise{noise}_r{i+1}.log",
                    check=False,
                )
                parsed_runs.append(parse_verifier_output(out))

            states = [int(r["states"]) for r in parsed_runs if int(r["states"]) >= 0]
            rules = [int(r["rules"]) for r in parsed_runs if int(r["rules"]) >= 0]
            runtimes = [float(r["runtime_s"]) for r in parsed_runs if float(r["runtime_s"]) >= 0]
            pass_count = sum(1 for r in parsed_runs if r["status"] == "pass")
            fail_count = sum(1 for r in parsed_runs if r["status"] == "fail")
            resource_exhausted_count = sum(1 for r in parsed_runs if r["status"] == "resource_exhausted")
            invariant = next((str(r["invariant"]) for r in parsed_runs if r["invariant"]), "")

            repeat_rows.append(
                {
                    "model": model_name,
                    "fine_noise": noise,
                    "repeats": REPEAT_COUNT,
                    "pass_count": pass_count,
                    "fail_count": fail_count,
                    "resource_exhausted_count": resource_exhausted_count,
                    "invariant": invariant,
                    "states_median": int(statistics.median(states)) if states else -1,
                    "states_min": min(states) if states else -1,
                    "states_max": max(states) if states else -1,
                    "rules_median": int(statistics.median(rules)) if rules else -1,
                    "rules_min": min(rules) if rules else -1,
                    "rules_max": max(rules) if rules else -1,
                    "runtime_median_s": round(float(statistics.median(runtimes)), 3) if runtimes else -1.0,
                    "runtime_min_s": round(min(runtimes), 3) if runtimes else -1.0,
                    "runtime_max_s": round(max(runtimes), 3) if runtimes else -1.0,
                }
            )
    finally:
        model_path.write_text(original_text, encoding="utf-8")
        prolog_path.write_text(original_prolog, encoding="utf-8")
        run_cmd([f"./{build_script}"], SECUR, f"boundary_build_{model_name}_restore.log", check=False)

    return {"sweep": sweep_rows, "repeat": repeat_rows}


def run_nsl_queue_ratio_sensitivity() -> List[Dict[str, object]]:
    model_path = SECUR / "ns_fuzzy_auth.m"
    original_model = model_path.read_text(encoding="utf-8")
    prolog_path = INCLUDE / "mu_prolog.inc"
    original_prolog = prolog_path.read_text(encoding="utf-8")

    rows: List[Dict[str, object]] = []
    try:
        patch_fine_noise(model_path, original_model, RATIO_SWEEP_NOISE)
        for ratio in RATIO_SWEEP:
            patch_queue_ratio(prolog_path, original_prolog, ratio)
            run_cmd(["./build_ns_fuzzy_auth.sh"], SECUR, f"boundary_build_nsl_ratio_{ratio}.log")
            out = run_cmd(
                ["./ns_fuzzy_auth_verifier", "-ndl", "-pn", "-pr", "-m512"],
                SECUR,
                f"boundary_run_nsl_ratio_{ratio}.log",
                check=False,
            )
            parsed = parse_verifier_output(out)
            rows.append(
                {
                    "model": "nsl",
                    "fine_noise": RATIO_SWEEP_NOISE,
                    "queue_ratio": ratio,
                    **parsed,
                }
            )
    finally:
        model_path.write_text(original_model, encoding="utf-8")
        prolog_path.write_text(original_prolog, encoding="utf-8")
        run_cmd(["./build_ns_fuzzy_auth.sh"], SECUR, "boundary_build_nsl_ratio_restore.log", check=False)

    return rows


def main() -> int:
    TABLES.mkdir(parents=True, exist_ok=True)
    LOGS.mkdir(parents=True, exist_ok=True)

    all_sweep: List[Dict[str, object]] = []
    all_repeat: List[Dict[str, object]] = []

    configs = [
        {
            "model_name": "nsl",
            "model_file": "ns_fuzzy_auth.m",
            "build_script": "build_ns_fuzzy_auth.sh",
            "verifier_exe": "ns_fuzzy_auth_verifier",
        },
        {
            "model_name": "nssk",
            "model_file": "nssk_fuzzy_auth.m",
            "build_script": "build_nssk_fuzzy_auth.sh",
            "verifier_exe": "nssk_fuzzy_auth_verifier",
        },
    ]

    for cfg in configs:
        out = run_model_sweep(**cfg)
        all_sweep.extend(out["sweep"])
        all_repeat.extend(out["repeat"])

    ratio_rows = run_nsl_queue_ratio_sensitivity()

    write_csv(
        TABLES / "protocol_boundary_noise_sweep.csv",
        all_sweep,
        ["model", "fine_noise", "status", "invariant", "states", "rules", "runtime_s", "state_bits", "queue_capacity_states"],
    )
    write_csv(
        TABLES / "protocol_boundary_repeatability.csv",
        all_repeat,
        [
            "model",
            "fine_noise",
            "repeats",
            "pass_count",
            "fail_count",
            "resource_exhausted_count",
            "invariant",
            "states_median",
            "states_min",
            "states_max",
            "rules_median",
            "rules_min",
            "rules_max",
            "runtime_median_s",
            "runtime_min_s",
            "runtime_max_s",
        ],
    )
    write_csv(
        TABLES / "nsl_queue_ratio_sensitivity.csv",
        ratio_rows,
        ["model", "fine_noise", "queue_ratio", "status", "invariant", "states", "rules", "runtime_s", "state_bits", "queue_capacity_states"],
    )

    print("Wrote:")
    print(" - artifact/tables/protocol_boundary_noise_sweep.csv")
    print(" - artifact/tables/protocol_boundary_repeatability.csv")
    print(" - artifact/tables/nsl_queue_ratio_sensitivity.csv")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
