-- Snippet: external fuzzy leakage update using real(4,2)

Type
  Real4_2 : real(4,2);

  FuzzyNumber : Record
    mean  : Real4_2;
    sigma : Real4_2;
  End;

Var
  KeyA       : FuzzyNumber;
  LeakFlag   : boolean;

Extern Procedure LeakInformation(
  cur_mean: Real4_2; cur_sigma: Real4_2;
  observed: Real4_2; noise: Real4_2;
  Var out_mean: Real4_2; Var out_sigma: Real4_2;
  Var one_bit_leak: boolean
);

Startstate "Init fuzzy key"
  -- Approximate total ignorance by a very wide Gaussian.
  KeyA.mean := 128;
  KeyA.sigma := 120;
  LeakFlag := false;
End;

Rule "Side-channel update on KeyA"
Begin
  LeakInformation(KeyA.mean, KeyA.sigma,
                  129, 5,
                  KeyA.mean, KeyA.sigma,
                  LeakFlag);
End;
