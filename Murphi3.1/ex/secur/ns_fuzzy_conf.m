--------------------------------------------------------------------------------
--
-- Needham-Schroeder (public-key style, steps 3/6/7) with fuzzy side-channel
-- leakage integrated into intruder capabilities.
--
-- This model uses explicit finite ranges (no scalarset/multiset) so it
-- remains compatible with the current patched compiler build.
--
--------------------------------------------------------------------------------

const
  FIXED: true;  -- Lowe's fix: initiator checks responder identity in step 6.

  A: 0;         -- initiator id
  B: 1;         -- responder id
  I: 2;         -- intruder id

type
  Real4_2: real(4,2);

  AgentId: 0..2;
  InitiatorId: A..A;
  ResponderId: B..B;
  IntruderId: I..I;

  MessageType: enum {
    M_NonceAddress,              -- {Na, A}Kb
    M_NonceNonceAddress,         -- {Na, Nb, B}Ka
    M_Nonce                      -- {Nb}Kb
  };

  Message: record
    valid:   boolean;
    source:  AgentId;
    dest:    AgentId;
    key:     AgentId;
    mType:   MessageType;
    nonce1:  AgentId;
    nonce2:  AgentId;
    address: AgentId;
  end;

  InitiatorState: enum {
    I_SLEEP,
    I_WAIT,
    I_COMMIT
  };

  ResponderState: enum {
    R_SLEEP,
    R_WAIT,
    R_COMMIT
  };

  FuzzyNumber: record
    mean:  Real4_2;
    sigma: Real4_2;
  end;

  LeakPhase: enum {
    LP_NONE,
    LP_COARSE_DONE,
    LP_FINE_DONE
  };

var
  net: Message;                        -- single-slot network

  init_state: InitiatorState;
  init_responder: AgentId;

  resp_state: ResponderState;
  resp_initiator: AgentId;

  intr_known_nonce: array[AgentId] of boolean;
  intr_has_record: boolean;
  intr_record: Message;

  leakedIniKey: FuzzyNumber;           -- intruder estimate of initiator key
  leakOneBit: boolean;
  leakPhase: LeakPhase;

Extern Procedure LeakInformation(
  cur_mean: Real4_2; cur_sigma: Real4_2;
  observed: Real4_2; noise: Real4_2;
  Var out_mean: Real4_2; Var out_sigma: Real4_2;
  Var one_bit_leak: boolean
);


--------------------------------------------------------------------------------
-- protocol rules
--------------------------------------------------------------------------------

rule "initiator starts protocol with responder (step 3)"
  init_state = I_SLEEP &
  !net.valid
==>
begin
  undefine net;
  net.valid  := true;
  net.source := A;
  net.dest   := B;
  net.key    := B;
  net.mType  := M_NonceAddress;
  net.nonce1 := A;
  net.nonce2 := A;

  init_state := I_WAIT;
  init_responder := B;
end;

rule "initiator starts protocol with intruder (step 3)"
  init_state = I_SLEEP &
  !net.valid
==>
begin
  undefine net;
  net.valid  := true;
  net.source := A;
  net.dest   := I;
  net.key    := I;
  net.mType  := M_NonceAddress;
  net.nonce1 := A;
  net.nonce2 := A;

  init_state := I_WAIT;
  init_responder := I;
end;

rule "initiator reacts to message (steps 6/7)"
  init_state = I_WAIT &
  net.valid &
  net.dest = A &
  net.source = I
==>
var
  inM: Message;
  outM: Message;
begin
  inM := net;
  net.valid := false;

  if inM.key = A then
    if inM.mType = M_NonceNonceAddress then
      if inM.nonce1 = A &
         (!FIXED | inM.address = init_responder) then
        undefine outM;
        outM.valid  := true;
        outM.source := A;
        outM.dest   := init_responder;
        outM.key    := init_responder;
        outM.mType  := M_Nonce;
        outM.nonce1 := inM.nonce2;
        net := outM;

        init_state := I_COMMIT;
      end;
    end;
  end;
end;

rule "responder reacts to initiator nonce (steps 3/6)"
  resp_state = R_SLEEP &
  net.valid &
  net.dest = B &
  net.source = I
==>
var
  inM: Message;
  outM: Message;
begin
  inM := net;
  net.valid := false;

  if inM.key = B then
    if inM.mType = M_NonceAddress then
      undefine outM;
      outM.valid   := true;
      outM.source  := B;
      outM.dest    := inM.nonce2;
      outM.key     := inM.nonce2;
      outM.mType   := M_NonceNonceAddress;
      outM.nonce1  := inM.nonce1;
      outM.nonce2  := B;
      outM.address := B;
      net := outM;

      resp_state := R_WAIT;
      resp_initiator := inM.nonce2;
    end;
  end;
end;

rule "responder reacts to own nonce (step 7)"
  resp_state = R_WAIT &
  net.valid &
  net.dest = B &
  net.source = I
==>
var
  inM: Message;
begin
  inM := net;
  net.valid := false;

  if inM.key = B then
    if inM.mType = M_Nonce then
      if inM.nonce1 = B then
        resp_state := R_COMMIT;
      end;
    end;
  end;
end;


--------------------------------------------------------------------------------
-- intruder rules
--------------------------------------------------------------------------------

rule "intruder intercepts"
  net.valid &
  net.source != I
==>
var
  inM: Message;
begin
  inM := net;
  net.valid := false;

  if inM.key = I |
     (leakPhase = LP_FINE_DONE & inM.key = A) then
    intr_known_nonce[inM.nonce1] := true;
    if inM.mType = M_NonceNonceAddress then
      intr_known_nonce[inM.nonce2] := true;
    end;
  else
    intr_record := inM;
    intr_record.source := I;
    intr_record.dest := I;
    intr_has_record := true;
  end;
end;

rule "intruder replays recorded message to initiator"
  intr_has_record &
  !net.valid
==>
begin
  net := intr_record;
  net.valid := true;
  net.source := I;
  net.dest := A;
end;

rule "intruder replays recorded message to responder"
  intr_has_record &
  !net.valid
==>
begin
  net := intr_record;
  net.valid := true;
  net.source := I;
  net.dest := B;
end;

rule "intruder forges {Nb}Kb after key leakage"
  leakPhase = LP_FINE_DONE &
  leakOneBit &
  intr_known_nonce[B] &
  !net.valid
==>
begin
  undefine net;
  net.valid  := true;
  net.source := I;
  net.dest   := B;
  net.key    := B;
  net.mType  := M_Nonce;
  net.nonce1 := B;
end;


--------------------------------------------------------------------------------
-- side-channel rules
--------------------------------------------------------------------------------

rule "intruder side-channel leak (coarse)"
  leakPhase = LP_NONE
==>
begin
  LeakInformation(leakedIniKey.mean, leakedIniKey.sigma,
                  128, 40,
                  leakedIniKey.mean, leakedIniKey.sigma,
                  leakOneBit);
  leakPhase := LP_COARSE_DONE;
end;

rule "intruder side-channel leak (fine)"
  leakPhase = LP_COARSE_DONE
==>
begin
  LeakInformation(leakedIniKey.mean, leakedIniKey.sigma,
                  129, 5,
                  leakedIniKey.mean, leakedIniKey.sigma,
                  leakOneBit);
  leakPhase := LP_FINE_DONE;
end;


--------------------------------------------------------------------------------
-- startstate
--------------------------------------------------------------------------------

startstate
  undefine net;
  net.valid := false;

  init_state := I_SLEEP;
  init_responder := B;

  resp_state := R_SLEEP;
  resp_initiator := A;

  for x: AgentId do
    intr_known_nonce[x] := false;
  end;
  intr_known_nonce[I] := true;

  intr_has_record := false;
  undefine intr_record;

  leakedIniKey.mean := 128;
  leakedIniKey.sigma := 120;
  leakOneBit := false;
  leakPhase := LP_NONE;
end;


--------------------------------------------------------------------------------
-- invariants
--------------------------------------------------------------------------------

invariant "responder correctly authenticated"
  forall i: InitiatorId do
    init_state = I_COMMIT &
    init_responder = B
    ->
    resp_initiator = i &
    (resp_state = R_WAIT | resp_state = R_COMMIT)
  end;

invariant "initiator correctly authenticated"
  forall r: ResponderId do
    resp_state = R_COMMIT &
    resp_initiator = A
    ->
    init_state = I_COMMIT &
    init_responder = r
  end;

invariant "Nb remains confidential from intruder"
  !intr_known_nonce[B];

invariant "one-bit flag implies at least one leak step"
  leakOneBit -> leakPhase != LP_NONE;
