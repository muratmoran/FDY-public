#!/usr/bin/env python3
"""Build an NSL dependency matrix CSV from a Murphi model.

The exported matrix is Variables x Equations as required by
`reduct_concept_lattice.py`.

Rows (variables) are protocol-state attributes; columns (equations) are
security-relevant rules/invariants extracted from the model file.
"""

from __future__ import annotations

import argparse
import csv
import re
from pathlib import Path
from typing import Iterable, List, Sequence, Tuple


DEFAULT_ATTRIBUTES = [
    "init_state",
    "init_responder",
    "resp_state",
    "resp_initiator",
    "intr_known_nonce",
    "intr_has_record",
    "intr_record",
    "net.valid",
    "net.source",
    "net.dest",
    "net.key",
    "net.mType",
    "net.nonce1",
    "net.nonce2",
    "net.address",
    "red_ctx_c",
    "red_ctx_d",
]


def parse_rules(model_text: str) -> List[Tuple[str, str]]:
    blocks: List[Tuple[str, str]] = []
    for match in re.finditer(
        r'\brule\s+"([^"]+)"\n(.*?)(?=\n\brule\s+"|\n\bstartstate\b)',
        model_text,
        flags=re.S,
    ):
        name = match.group(1).strip()
        body = match.group(2)
        if "redundant context attribute" in name:
            # Ignore synthetic toggles; we only keep security-relevant rules.
            continue
        blocks.append((name, body))
    return blocks


def parse_invariants(model_text: str) -> List[Tuple[str, str]]:
    blocks: List[Tuple[str, str]] = []
    for match in re.finditer(
        r'\binvariant\s+"([^"]+)"\n(.*?)(?=\n\binvariant\s+"|\Z)',
        model_text,
        flags=re.S,
    ):
        name = f'inv:{match.group(1).strip()}'
        body = match.group(2)
        blocks.append((name, body))
    return blocks


def attr_pattern(attribute: str) -> str:
    if attribute.startswith("net."):
        field = re.escape(attribute.split(".", 1)[1])
        # Net field may appear via net, inM, or outM aliases.
        return rf"\b(?:net|inM|outM)\.{field}\b"
    return rf"\b{re.escape(attribute)}\b"


def matrix_rows(
    attributes: Sequence[str], equations: Sequence[Tuple[str, str]]
) -> Iterable[Tuple[str, List[str]]]:
    for attr in attributes:
        pat = re.compile(attr_pattern(attr))
        row = ["1" if pat.search(eq_body) else "0" for _, eq_body in equations]
        yield attr, row


def run(args: argparse.Namespace) -> int:
    model_path = Path(args.model)
    text = model_path.read_text(encoding="utf-8")

    rules = parse_rules(text)
    invariants = parse_invariants(text)
    equations = rules + invariants
    if not equations:
        raise RuntimeError("No rules/invariants extracted from model.")

    out_path = Path(args.output)
    out_path.parent.mkdir(parents=True, exist_ok=True)

    with out_path.open("w", newline="", encoding="utf-8") as f:
        writer = csv.writer(f)
        writer.writerow(["Variable", *[name for name, _ in equations]])
        for attr, row in matrix_rows(DEFAULT_ATTRIBUTES, equations):
            writer.writerow([attr, *row])

    print(
        f"Wrote {out_path} ({len(DEFAULT_ATTRIBUTES)} attributes x {len(equations)} equations)"
    )
    return 0


def build_parser() -> argparse.ArgumentParser:
    p = argparse.ArgumentParser(description="Build NSL dependency matrix CSV from Murphi model.")
    p.add_argument(
        "--model",
        default="Murphi3.1/ex/secur/ns_fuzzy_auth_safe_fullctx.m",
        help="Path to Murphi model file",
    )
    p.add_argument(
        "--output",
        default="Murphi3.1/tools/nsl_dependency.csv",
        help="Output CSV path",
    )
    return p


def main() -> int:
    return run(build_parser().parse_args())


if __name__ == "__main__":
    raise SystemExit(main())

