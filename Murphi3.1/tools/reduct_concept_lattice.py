#!/usr/bin/env python3
"""Exact attribute reducts from a dependency matrix (CSV).

Input format (Variables x Equations):
- Header row: first cell is a label (ignored), remaining cells are equation IDs.
- First column: variable names.
- Remaining cells: dependency values (typically 0/1, but any categorical values are accepted).

The script treats equations as objects and variables as attributes, computes the
exact minimal reducts via discernibility-based exact hitting sets, and reports
redundant variables.
"""

from __future__ import annotations

import argparse
import csv
import json
import sys
from dataclasses import dataclass
from pathlib import Path
from typing import Iterable, List, Sequence, Set, Tuple


@dataclass
class Context:
    variables: List[str]
    equations: List[str]
    # values[var_idx][eq_idx]
    values: List[List[str]]


def read_context(csv_path: Path) -> Context:
    with csv_path.open("r", newline="", encoding="utf-8") as f:
        rows = list(csv.reader(f))

    if len(rows) < 2:
        raise ValueError("CSV must contain a header and at least one variable row.")

    header = rows[0]
    if len(header) < 2:
        raise ValueError("CSV header must contain at least one equation column.")

    equations = [cell.strip() for cell in header[1:]]
    if any(not e for e in equations):
        raise ValueError("Equation names in header must be non-empty.")

    variables: List[str] = []
    values: List[List[str]] = []

    expected_width = len(equations) + 1
    for row_idx, row in enumerate(rows[1:], start=2):
        if len(row) != expected_width:
            raise ValueError(
                f"Row {row_idx} has {len(row)} columns, expected {expected_width}."
            )
        var_name = row[0].strip()
        if not var_name:
            raise ValueError(f"Row {row_idx} has empty variable name.")
        variables.append(var_name)
        values.append([cell.strip() for cell in row[1:]])

    if len(set(variables)) != len(variables):
        raise ValueError("Variable names must be unique.")

    return Context(variables=variables, equations=equations, values=values)


def discernibility_sets(ctx: Context) -> Tuple[List[Set[int]], bool]:
    """Returns non-empty discernibility sets; plus flag for indistinguishable pairs."""
    num_vars = len(ctx.variables)
    num_eqs = len(ctx.equations)

    # object profiles per equation: tuple over variables
    profiles: List[Tuple[str, ...]] = []
    for eq_idx in range(num_eqs):
        profiles.append(tuple(ctx.values[var_idx][eq_idx] for var_idx in range(num_vars)))

    sets: List[Set[int]] = []
    has_inherent_collision = False

    for i in range(num_eqs):
        for j in range(i + 1, num_eqs):
            diff = {k for k in range(num_vars) if profiles[i][k] != profiles[j][k]}
            if not diff:
                has_inherent_collision = True
            else:
                sets.append(diff)

    # Remove redundant supersets to speed up exact search.
    minimal: List[Set[int]] = []
    for s in sorted(sets, key=lambda x: (len(x), sorted(x))):
        if any(m.issubset(s) for m in minimal):
            continue
        minimal.append(s)

    return minimal, has_inherent_collision


class SearchLimitExceeded(RuntimeError):
    pass


def exact_reducts(
    dsets: Sequence[Set[int]], num_attrs: int, max_nodes: int
) -> List[Set[int]]:
    if not dsets:
        return [set()]

    solutions: List[Set[int]] = []
    visited = 0

    def dominated(candidate: Set[int]) -> bool:
        return any(sol.issubset(candidate) for sol in solutions)

    def add_solution(sol: Set[int]) -> None:
        nonlocal solutions
        solutions = [s for s in solutions if not sol.issubset(s)]
        solutions.append(set(sol))

    def recurse(chosen: Set[int], remaining: Sequence[Set[int]]) -> None:
        nonlocal visited
        visited += 1
        if visited > max_nodes:
            raise SearchLimitExceeded(
                f"Exact reduct search exceeded max nodes ({max_nodes})."
            )

        if dominated(chosen):
            return

        if not remaining:
            add_solution(chosen)
            return

        pivot = min(remaining, key=len)
        for attr in sorted(pivot):
            if attr in chosen:
                continue
            next_chosen = set(chosen)
            next_chosen.add(attr)
            if dominated(next_chosen):
                continue
            next_remaining = [s for s in remaining if attr not in s]
            recurse(next_chosen, next_remaining)

    recurse(set(), list(dsets))

    # Keep only minimal cardinality solutions? No, all minimal subset reducts required.
    # sort for stable output.
    return sorted(solutions, key=lambda s: (len(s), sorted(s)))


def run(args: argparse.Namespace) -> int:
    ctx = read_context(Path(args.input))

    if len(ctx.variables) > args.max_attributes:
        raise RuntimeError(
            f"Exact reduct disabled: {len(ctx.variables)} attributes exceed --max-attributes={args.max_attributes}."
        )

    dsets, collisions = discernibility_sets(ctx)
    reduct_sets = exact_reducts(dsets, len(ctx.variables), args.max_nodes)

    reducts_named = [
        [ctx.variables[idx] for idx in sorted(red)] for red in reduct_sets
    ]

    if reduct_sets:
        core = set.intersection(*reduct_sets)
        used = set.union(*reduct_sets)
    else:
        core = set()
        used = set()

    redundant = [ctx.variables[i] for i in range(len(ctx.variables)) if i not in used]

    result = {
        "input": str(args.input),
        "variables": ctx.variables,
        "equations": ctx.equations,
        "discernibility_set_count": len(dsets),
        "has_inherent_indistinguishable_equations": collisions,
        "num_reducts": len(reducts_named),
        "reducts": reducts_named,
        "core_attributes": [ctx.variables[i] for i in sorted(core)],
        "redundant_variables": redundant,
    }

    print(json.dumps(result, indent=2))

    if args.output:
        output_path = Path(args.output)
        output_path.write_text(json.dumps(result, indent=2) + "\n", encoding="utf-8")

    return 0


def build_parser() -> argparse.ArgumentParser:
    p = argparse.ArgumentParser(description="Exact reducts via concept-context discernibility.")
    p.add_argument("--input", required=True, help="Dependency matrix CSV (Variables x Equations)")
    p.add_argument("--output", help="Optional JSON output file path")
    p.add_argument(
        "--max-attributes",
        type=int,
        default=24,
        help="Fail hard if attribute count exceeds this value (default: 24)",
    )
    p.add_argument(
        "--max-nodes",
        type=int,
        default=5_000_000,
        help="Fail hard if exact search explores more than this many nodes",
    )
    return p


def main() -> int:
    parser = build_parser()
    args = parser.parse_args()
    try:
        return run(args)
    except (ValueError, RuntimeError, SearchLimitExceeded) as exc:
        print(f"ERROR: {exc}", file=sys.stderr)
        return 2


if __name__ == "__main__":
    raise SystemExit(main())
