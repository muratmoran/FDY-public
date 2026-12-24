# Artifact Reproduction

Single-command reproduction:

```bash
./artifact/run_all.sh
```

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
- `artifact/tables/nsl_dependency_reduct.json`: exact concept-lattice reduct output on NSL-derived dependency matrix.
- `artifact/tables/protocol_boundary_noise_sweep.csv`: NSL/NSSK protocol-level boundary sweep (run via `python3 artifact/run_protocol_boundary_sweep.py`).
- `artifact/tables/protocol_boundary_repeatability.csv`: NSL/NSSK boundary repeatability at selected noise points.
- `artifact/tables/nsl_queue_ratio_sensitivity.csv`: NSL high-noise sensitivity to Murphi queue ratio.
- `artifact/tables/environment.json`: machine/toolchain metadata.
- `artifact/tables/command_map.csv`: table-cell-to-command mapping.
