--------------------------------------------------------------------------------
--
-- Needham-Schroeder (public-key style, steps 3/6/7) baseline model.
-- No side-channel leakage enabled.
--
--------------------------------------------------------------------------------

const
  FIXED: true;

  A: 0;
  B: 1;
  I: 2;

type
  AgentId: 0..2;

  MessageType: enum {
    M_NonceAddress,
    M_NonceNonceAddress,
    M_Nonce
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

var
  net: Message;

  init_state: InitiatorState;
  init_responder: AgentId;

  resp_state: ResponderState;
  resp_initiator: AgentId;

  intr_known_nonce: array[AgentId] of boolean;
  intr_has_record: boolean;
  intr_record: Message;

  -- Redundant context attributes (mapped from sample matrix C,D).
  -- They do not affect protocol/intruder logic and are included only to
  -- measure state-space growth before concept-lattice pruning.
  red_ctx_c: boolean;
  red_ctx_d: boolean;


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

rule "intruder intercepts"
  net.valid &
  net.source != I
==>
var
  inM: Message;
begin
  inM := net;
  net.valid := false;

  if inM.key = I then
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

rule "redundant context attribute C toggles"
  !net.valid &
  !red_ctx_c
==>
begin
  red_ctx_c := true;
end;

rule "redundant context attribute D toggles"
  !net.valid &
  !red_ctx_d
==>
begin
  red_ctx_d := true;
end;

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

  red_ctx_c := false;
  red_ctx_d := false;
end;

invariant "responder correctly authenticated"
  resp_state = R_COMMIT ->
    init_state = I_COMMIT &
    init_responder = B &
    resp_initiator = A;

invariant "initiator only commits with responder path"
  init_state = I_COMMIT ->
    (resp_state = R_WAIT | resp_state = R_COMMIT) &
    resp_initiator = A;
