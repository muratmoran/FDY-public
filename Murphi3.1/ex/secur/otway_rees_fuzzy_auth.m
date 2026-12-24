--------------------------------------------------------------------------------
--
-- Otway-Rees-style symmetric-key model (abstracted)
-- Fuzzy-leaky variant: side-channel leakage accumulates on session key K_AB.
--
--------------------------------------------------------------------------------

const
  A: 0;
  B: 1;
  S: 2;
  I: 3;

type
  Real4_2: real(4,2);

  AgentId: 0..3;

  InitiatorId: A..A;
  ResponderId: B..B;
  IntruderId: I..I;

  KeyId: enum {
    K_NONE,
    K_A,
    K_B,
    K_S,
    K_AB
  };

  MessageType: enum {
    M_REQ,
    M_RESP_PKG,
    M_TICKET,
    M_CHAL,
    M_RESP
  };

  Message: record
    valid:   boolean;
    source:  AgentId;
    dest:    AgentId;
    key:     KeyId;
    mType:   MessageType;
    na:      AgentId;
    nb:      AgentId;
    kab:     KeyId;
    client:  AgentId;
    target:  AgentId;
  end;

  InitiatorState: enum {
    IA_SLEEP,
    IA_WAIT_PKG,
    IA_WAIT_CHAL,
    IA_COMMIT
  };

  ResponderState: enum {
    RB_SLEEP,
    RB_WAIT_RESP,
    RB_COMMIT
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
  net: Message;

  a_state: InitiatorState;
  a_partner: AgentId;
  a_kab: KeyId;

  b_state: ResponderState;
  b_initiator: AgentId;
  b_kab: KeyId;
  b_nonce: AgentId;

  intr_has_record: boolean;
  intr_record: Message;
  intr_known_nb: boolean;
  intr_nb: AgentId;

  leakedSession: FuzzyNumber;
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

rule "A starts Otway-Rees request to server"
  a_state = IA_SLEEP &
  !net.valid
==>
begin
  undefine net;
  net.valid  := true;
  net.source := A;
  net.dest   := S;
  net.key    := K_NONE;
  net.mType  := M_REQ;
  net.na     := A;
  net.target := B;

  a_state := IA_WAIT_PKG;
  a_partner := B;
end;

rule "Server responds with package to initiator"
  net.valid &
  net.dest = S &
  net.source = I
==>
var
  inM: Message;
  outM: Message;
begin
  inM := net;
  net.valid := false;

  if inM.key = K_NONE & inM.mType = M_REQ then
    undefine outM;
    outM.valid  := true;
    outM.source := S;
    outM.dest   := inM.na;
    outM.key    := K_A;
    outM.mType  := M_RESP_PKG;
    outM.na     := inM.na;
    outM.kab    := K_AB;
    outM.client := inM.na;
    outM.target := inM.target;
    net := outM;
  end;
end;

rule "Initiator processes server package and sends ticket"
  a_state = IA_WAIT_PKG &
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

  if inM.key = K_A & inM.mType = M_RESP_PKG then
    if inM.na = A then
      a_kab := inM.kab;

      undefine outM;
      outM.valid  := true;
      outM.source := A;
      outM.dest   := inM.target;
      outM.key    := K_B;
      outM.mType  := M_TICKET;
      outM.kab    := inM.kab;
      outM.client := A;
      net := outM;

      a_state := IA_WAIT_CHAL;
    end;
  end;
end;

rule "Responder processes ticket and sends challenge"
  b_state = RB_SLEEP &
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

  if inM.key = K_B & inM.mType = M_TICKET then
    b_kab := inM.kab;
    b_initiator := inM.client;
    b_nonce := B;

    undefine outM;
    outM.valid  := true;
    outM.source := B;
    outM.dest   := inM.client;
    outM.key    := inM.kab;
    outM.mType  := M_CHAL;
    outM.nb     := B;
    net := outM;

    b_state := RB_WAIT_RESP;
  end;
end;

rule "Initiator answers responder challenge"
  a_state = IA_WAIT_CHAL &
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

  if inM.key = a_kab & inM.mType = M_CHAL then
    undefine outM;
    outM.valid  := true;
    outM.source := A;
    outM.dest   := B;
    outM.key    := a_kab;
    outM.mType  := M_RESP;
    outM.nb     := inM.nb;
    net := outM;

    a_state := IA_COMMIT;
  end;
end;

rule "Responder verifies challenge response"
  b_state = RB_WAIT_RESP &
  net.valid &
  net.dest = B &
  net.source = I
==>
var
  inM: Message;
begin
  inM := net;
  net.valid := false;

  if inM.key = b_kab & inM.mType = M_RESP then
    if inM.nb = b_nonce then
      b_state := RB_COMMIT;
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

  intr_record := inM;
  intr_record.source := I;
  intr_record.dest := I;
  intr_has_record := true;

  if inM.key = K_NONE |
     (leakPhase = LP_FINE_DONE & leakOneBit & inM.key = K_AB) then
    if inM.mType = M_CHAL then
      intr_known_nb := true;
      intr_nb := inM.nb;
    end;
  end;
end;

rule "intruder replays recorded message to server"
  intr_has_record &
  !net.valid
==>
begin
  net := intr_record;
  net.valid := true;
  net.source := I;
  net.dest := S;
  intr_has_record := false;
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
  intr_has_record := false;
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
  intr_has_record := false;
end;

rule "intruder forges challenge response after leakage"
  leakPhase = LP_FINE_DONE &
  leakOneBit &
  b_state = RB_WAIT_RESP &
  intr_known_nb &
  !net.valid
==>
begin
  undefine net;
  net.valid  := true;
  net.source := I;
  net.dest   := B;
  net.key    := K_AB;
  net.mType  := M_RESP;
  net.nb     := intr_nb;
end;


--------------------------------------------------------------------------------
-- side-channel rules
--------------------------------------------------------------------------------

rule "intruder side-channel leak (coarse otway-rees session-key reading)"
  leakPhase = LP_NONE
==>
begin
  LeakInformation(leakedSession.mean, leakedSession.sigma,
                  64, 35,
                  leakedSession.mean, leakedSession.sigma,
                  leakOneBit);
  leakPhase := LP_COARSE_DONE;
end;

rule "intruder side-channel leak (fine otway-rees session-key reading)"
  leakPhase = LP_COARSE_DONE
==>
begin
  LeakInformation(leakedSession.mean, leakedSession.sigma,
                  63, 4,
                  leakedSession.mean, leakedSession.sigma,
                  leakOneBit);
  leakPhase := LP_FINE_DONE;
end;


--------------------------------------------------------------------------------
-- startstate
--------------------------------------------------------------------------------

startstate
  undefine net;
  net.valid := false;

  a_state := IA_SLEEP;
  a_partner := B;
  a_kab := K_AB;

  b_state := RB_SLEEP;
  b_initiator := A;
  b_kab := K_AB;
  b_nonce := B;

  intr_has_record := false;
  undefine intr_record;
  intr_known_nb := false;
  intr_nb := A;

  leakedSession.mean := 64;
  leakedSession.sigma := 100;
  leakOneBit := false;
  leakPhase := LP_NONE;
end;


--------------------------------------------------------------------------------
-- invariants
--------------------------------------------------------------------------------

invariant "responder authenticated initiator"
  forall i: InitiatorId do
    b_state = RB_COMMIT ->
      a_state = IA_COMMIT &
      a_partner = B &
      b_initiator = i
  end;

invariant "initiator commits only for responder B"
  forall r: ResponderId do
    a_state = IA_COMMIT -> a_partner = r
  end;

invariant "one-bit flag implies at least one leak"
  leakOneBit -> leakPhase != LP_NONE;
