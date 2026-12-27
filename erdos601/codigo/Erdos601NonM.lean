import Mathlib

/-!
# Erdős #601: Atharva's gate `T_κ` gives small "infinitely often equal" and dominating families

The definitions `Desc`, `Catalog`, `Ix` and `TupleGate` are transcribed from Atharva's file
`Erdos601TupleReplay.lean` (repository atharva4567/erdos-601-rayless-graphs).
They are restated here, so this file does not import or run any third-party code.

Main results (for an infinite cardinal `κ`):
* `TupleGate.ioe_family`: there are functions `F c : ℕ → ℕ`, `c : Ix κ`, such that every
  `x : ℕ → ℕ` agrees with some `F c` at infinitely many arguments.
* `TupleGate.dominating_family`: there are functions `D c : ℕ → ℕ`, `c : Ix κ`, such that every
  `x : ℕ → ℕ` is bounded everywhere by some `D c`.
* `card_Ix`: the index type `Ix κ` has cardinality `κ`.
By Bartoszyński's characterization of non(𝓜) the first family gives non(𝓜) ≤ κ;
the second gives 𝔡 ≤ κ. Those two consequences use classical theorems that are not in Mathlib.
-/

universe u

namespace Erdos601NonM

open Cardinal

/-- Strict descent of the ranks attached to the traversed edges. -/
def Desc {R K : Type u} [LinearOrder R] (s : List (R × K)) : Prop :=
  s.Pairwise (fun a b => b.1 < a.1)

/-- A single catalog of countable tuples of descending strings (Atharva). -/
structure Catalog (R K : Type u) [LinearOrder R] where
  row : K → ℕ → List (R × K)
  valid : ∀ c n, Desc (row c n)
  hits : ∀ g : ℕ → List (R × K) → K, ∃ c, ∀ n,
    ∃ s r t, row c n = s ++ (r, g n s) :: t

abbrev Ix (κ : Cardinal.{u}) := κ.ord.ToType

/-- Atharva's gate `T_κ`. -/
def TupleGate (κ : Cardinal.{u}) : Prop :=
  ∃ (R : Type u) (_ : LinearOrder R) (_ : WellFoundedLT R),
    #R ≤ κ ∧ Nonempty (Catalog R (Ix κ))

section Catalog

variable {R K : Type u} [LinearOrder R] (P : Catalog R K) (ι : ℕ ↪ K)

/-- Decoding letters back to natural numbers (junk value for letters outside `ι`). -/
noncomputable def dec : K → ℕ := Function.invFun ι

lemma dec_apply (m : ℕ) : dec ι (ι m) = m :=
  Function.leftInverse_invFun ι.injective m

lemma getElem?_hit {α : Type u} (s t : List α) (a : α) : (s ++ a :: t)[s.length]? = some a := by
  simp

/-- The function read off catalog entry `c`: its value at `⟪n, j⟫` is the
decoded `j`-th letter of row `n` (or `0` if the row is shorter). -/
noncomputable def ioeFun (c : K) (k : ℕ) : ℕ :=
  (((P.row c k.unpair.1)[k.unpair.2]?).map (fun p => dec ι p.2)).getD 0

theorem ioe (x : ℕ → ℕ) : ∃ c, {k | ioeFun P ι c k = x k}.Infinite := by
  obtain ⟨c, hc⟩ := P.hits (fun n s => ι (x (Nat.pair n s.length)))
  choose s r t hs using hc
  refine ⟨c, ?_⟩
  have key : ∀ n, ioeFun P ι c (Nat.pair n (s n).length) = x (Nat.pair n (s n).length) := by
    intro n
    simp only [ioeFun, Nat.unpair_pair]
    rw [hs n, getElem?_hit]
    simp [dec_apply]
  refine Set.infinite_of_injective_forall_mem (f := fun n => Nat.pair n (s n).length) ?_ key
  intro a b hab
  have := congrArg (fun k => (Nat.unpair k).1) hab
  simpa [Nat.unpair_pair] using this

/-- The bound read off catalog entry `c`: the sum of the decoded letters of row `n`. -/
noncomputable def domFun (c : K) (n : ℕ) : ℕ :=
  ((P.row c n).map (fun p => dec ι p.2)).sum

theorem dom (x : ℕ → ℕ) : ∃ c, ∀ n, x n ≤ domFun P ι c n := by
  obtain ⟨c, hc⟩ := P.hits (fun n _ => ι (x n))
  refine ⟨c, fun n => ?_⟩
  obtain ⟨s, r, t, hs⟩ := hc n
  have hmem : x n ∈ (P.row c n).map (fun p => dec ι p.2) := by
    rw [List.mem_map]
    exact ⟨(r, ι (x n)), by rw [hs]; simp, by simp [dec_apply]⟩
  exact List.le_sum_of_mem hmem

end Catalog

theorem card_Ix (κ : Cardinal.{u}) : #(Ix κ) = κ := Cardinal.mk_ord_toType κ

theorem infinite_Ix {κ : Cardinal.{u}} (hκ : ℵ₀ ≤ κ) : Infinite (Ix κ) := by
  rw [Cardinal.infinite_iff, card_Ix]; exact hκ

/-- `T_κ` gives `κ` functions such that every function agrees with one of them infinitely often. -/
theorem TupleGate.ioe_family {κ : Cardinal.{u}} (hκ : ℵ₀ ≤ κ) (hT : TupleGate κ) :
    ∃ F : Ix κ → ℕ → ℕ, ∀ x : ℕ → ℕ, ∃ c, {k | F c k = x k}.Infinite := by
  obtain ⟨R, _, _, _, ⟨P⟩⟩ := hT
  have := infinite_Ix hκ
  exact ⟨ioeFun P (Infinite.natEmbedding _), ioe P _⟩

/-- `T_κ` gives `κ` functions that dominate every function everywhere. -/
theorem TupleGate.dominating_family {κ : Cardinal.{u}} (hκ : ℵ₀ ≤ κ) (hT : TupleGate κ) :
    ∃ D : Ix κ → ℕ → ℕ, ∀ x : ℕ → ℕ, ∃ c, ∀ n, x n ≤ D c n := by
  obtain ⟨R, _, _, _, ⟨P⟩⟩ := hT
  have := infinite_Ix hκ
  exact ⟨domFun P (Infinite.natEmbedding _), dom P _⟩

end Erdos601NonM

#print axioms Erdos601NonM.TupleGate.ioe_family
#print axioms Erdos601NonM.TupleGate.dominating_family
#print axioms Erdos601NonM.card_Ix
