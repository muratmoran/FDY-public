# NSSK/Kerberos-style FDY Findings

## Scope
This report summarizes executed runs for the new symmetric-key Needham-Schroeder style model:
- `ex/secur/nssk_fuzzy_auth_safe.m`
- `ex/secur/nssk_fuzzy_auth.m`

## Build Commands
```bash
cd Murphi3.1/ex/secur
./build_nssk_fuzzy_auth_safe.sh
./build_nssk_fuzzy_auth.sh
```

## Verification Commands
```bash
./nssk_fuzzy_auth_safe_verifier -ndl -pn -pr -m512
./nssk_fuzzy_auth_verifier -ndl -pn -pr -m512
./nssk_fuzzy_auth_verifier -ndl -pn -tv -tf -m512
```

## Results (Executed)
- `nssk_safe`:
  - Status: `No error found`
  - State space: `36 states, 35 rules fired`
- `nssk_leaky`:
  - Status: `Invariant "responder authenticated initiator" failed`
  - State space: `1404 states, 1403 rules fired`

Machine-readable outputs:
- `artifact/tables/nssk_family_results.csv`
- `artifact/tables/nssk_leaky_trace_steps.csv`

## Attack Trace Summary
Observed attack path in leaky model:
1. Coarse and fine side-channel leaks fire, producing `leakPhase=LP_FINE_DONE` and `leakOneBit=true`.
2. Intruder relays A->S request and S->A package.
3. A sends ticket to B; intruder relays it.
4. B sends encrypted challenge `{Nb}K_AB`; intruder intercepts and learns `Nb` due leak-enabled key knowledge.
5. Intruder forges response under `K_AB` (`M_RESP`) without forwarding challenge to A.
6. B reaches `RB_COMMIT` while A remains `IA_WAIT_CHAL`.

This violates:
- `responder authenticated initiator`

## Security Interpretation
The crisp-safe baseline is secure under this abstraction, but accumulated fuzzy side-channel leakage enables challenge-response forgery under the session key, producing an authentication failure.
