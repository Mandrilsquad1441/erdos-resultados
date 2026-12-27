import Mathlib

/-!
Erdős #1175, successor cardinals (written by Claude Opus 5.5).

* `diag_succ`: for every infinite cardinal θ there is a graph of chromatic cardinal θ⁺ all of
  whose triangle-free subgraphs have chromatic cardinal ≤ θ.  This generalises Land's
  sequence-tree graph (Erdős #740, ZFC, 2026) from ℵ₁ to every successor cardinal; the
  skeleton follows the ℵ₁ proofs of Land / Chen / open-math-agents, with ℕ replaced by a type
  of cardinality θ and countable ordinals replaced by ordinals below θ⁺.
* `not_witness_diag`: hence λ = θ⁺ is not a witness for κ = θ⁺.
* `small_nonwitness`: no λ < κ is a witness (complete graph).
* `limit_nonwitness`: for κ = θ⁺, a limit cardinal that is a limit of non-witnesses is a
  non-witness (disjoint union of counterexamples).
* `least_witness`: for κ = θ⁺, the least witness, if any, is ≥ κ⁺ and is not a limit cardinal.

`chromaticCardinal` is copied verbatim from Formal Conjectures
(FormalConjecturesForMathlib/Combinatorics/SimpleGraph/Coloring/Vertex.lean), and `IsWitness κ λ`
is the body of `Erdos1175.erdos_1175` for fixed κ and μ = λ.
-/

open Cardinal SimpleGraph

universe u

namespace Erdos1175Succ

/-- Verbatim copy of `SimpleGraph.chromaticCardinal` from Formal Conjectures. -/
noncomputable def chromaticCardinal {V : Type u} (G : SimpleGraph V) : Cardinal.{u} :=
  sInf {κ : Cardinal.{u} | ∃ (C : Type u) (_ : Cardinal.mk C = κ), Nonempty (G.Coloring C)}

variable (θ : Cardinal.{u})

/-- Levels: the ordinals below θ⁺. -/
abbrev Index : Type u := (Order.succ θ).ord.ToType

/-- Values: a type of cardinality θ. -/
abbrev Val : Type u := θ.out

/-- Injective sequences of length < θ⁺ with values in a set of size θ. -/
structure Vertex : Type u where
  level : Index θ
  value : Set.Iio level → Val θ
  distinct : Function.Injective value

variable {θ}

/-- `a` is a proper initial segment of `b`. -/
def Below (a b : Vertex θ) : Prop :=
  ∃ h : a.level < b.level, ∀ i : Set.Iio a.level, a.value i = b.value ⟨i.1, i.2.trans h⟩

variable (θ)

/-- The comparability graph of the tree. -/
def host : SimpleGraph (Vertex θ) where
  Adj a b := Below a b ∨ Below b a
  symm := ⟨fun _ _ => Or.symm⟩
  loopless := ⟨fun _ h => h.elim (·.1.false) (·.1.false)⟩

lemma index_card : #(Index θ) = Order.succ θ := mk_ord_toType _

lemma no_coloring (hθ : ℵ₀ ≤ θ) (c : (host θ).Coloring (Val θ)) : False := by
  classical
  have hne : Nonempty (Val θ) := by
    rw [← Cardinal.mk_ne_zero_iff, Cardinal.mk_out]
    exact (aleph0_pos.trans_le hθ).ne'
  let x0 : Val θ := Classical.choice hne
  let wf : WellFounded (fun a b : Index θ => a < b) := wellFounded_lt
  let step (i : Index θ) (p : ∀ j : Index θ, j < i → Val θ) : Val θ :=
    if h : Function.Injective fun j : Set.Iio i => p j.1 j.2 then c ⟨i, _, h⟩ else x0
  let f : Index θ → Val θ := wf.fix step
  let trunc (i : Index θ) (j : Set.Iio i) := f j.1
  have eval (i) (hi : Function.Injective (trunc i)) : f i = c ⟨i, trunc i, hi⟩ :=
    (wf.fix_eq step i).trans (dite_eq_left hi)
  have sep {i j : Index θ} (hij : i < j)
      (hi : Function.Injective (trunc i)) (hj : Function.Injective (trunc j)) : f i ≠ f j := by
    rw [eval i hi, eval j hj]
    exact c.valid (Or.inl ⟨hij, fun _ => rfl⟩)
  have inj (i : Index θ) : Function.Injective (trunc i) := by
    induction i using wf.induction with
    | _ i ih => exact Function.Injective.of_lt_imp_ne fun a b h => sep h (ih _ a.2) (ih _ b.2)
  have hf : Function.Injective f :=
    Function.Injective.of_lt_imp_ne fun a b h => sep h (inj a) (inj b)
  have hle := Cardinal.mk_le_of_injective hf
  rw [index_card, Cardinal.mk_out] at hle
  exact absurd hle (not_le.mpr (Order.lt_succ θ))

lemma host_card (hθ : ℵ₀ ≤ θ) : chromaticCardinal (host θ) = Order.succ θ := by
  let c : (host θ).Coloring (Index θ) :=
    ⟨Vertex.level, fun h => h.elim (·.1.ne) (·.1.ne')⟩
  refine le_antisymm (csInf_le' ⟨Index θ, index_card θ, ⟨c⟩⟩)
    (le_csInf ⟨_, Index θ, index_card θ, ⟨c⟩⟩ ?_)
  rintro k ⟨C, rfl, ⟨cc⟩⟩
  by_contra! hk
  have hk' : #C ≤ #(Val θ) := by
    rw [Cardinal.mk_out]; exact Order.lt_succ_iff.mp hk
  obtain ⟨e⟩ := (Cardinal.le_def C (Val θ)).mp hk'
  exact no_coloring θ hθ ⟨fun v => e (cc v), fun hab he => cc.valid hab (e.injective he)⟩

variable {θ}

lemma below_unique {a b c : Vertex θ} (ha : Below a c) (hb : Below b c)
    (he : a.level = b.level) : a = b := by
  obtain ⟨a, fa, _⟩ := a
  obtain ⟨b, fb, _⟩ := b
  cases he
  obtain rfl : fa = fb := funext fun i => (ha.2 i).trans (hb.2 i).symm
  rfl

variable (θ)

/-- Every triangle-free subgraph is coloured by `Option (Val θ)`, a set of size θ:
colour `t` by the value of `t` at the length of a chosen `H`-neighbour below `t`. -/
lemma sub_card (hθ : ℵ₀ ≤ θ) (H : (host θ).Subgraph) (hH : H.coe.CliqueFree 3) :
    chromaticCardinal H.coe ≤ θ := by
  classical
  let P (b : H.verts) := ∃ a : H.verts, H.coe.Adj a b ∧ Below a.1 b.1
  let color (b : H.verts) : Option (Val θ) :=
    if h : P b then some (b.1.value ⟨h.choose.1.level, h.choose_spec.2.1⟩) else none
  have ordered {s t : H.verts} (hst : H.coe.Adj s t) (ht : Below s.1 t.1) :
      color s ≠ color t := by
    have pt : P t := ⟨s, hst, ht⟩
    simp only [color, dite_eq_left pt]
    split_ifs with ps
    · intro he
      obtain ⟨ha, ha'⟩ := ps.choose_spec
      obtain ⟨hb, hb'⟩ := pt.choose_spec
      have hab : Below ps.choose.1 t.1 :=
        ⟨ha'.1.trans ht.1, fun i => (ha'.2 i).trans (ht.2 _)⟩
      have := below_unique hab hb' (congrArg Subtype.val
        (t.1.distinct ((ht.2 _).symm.trans (Option.some.inj he))))
      exact hH _ (is3Clique_triple_iff.mpr ⟨ha, Subtype.ext this ▸ hb, hst⟩)
    · exact (Option.some_ne_none _).symm
  refine csInf_le' ⟨Option (Val θ), ?_, ⟨⟨fun a => color a, fun {a b} hab he => ?_⟩⟩⟩
  · rw [Cardinal.mk_option, Cardinal.mk_out]
    exact Cardinal.add_one_of_aleph0_le hθ
  · rcases H.adj_sub hab with h | h
    · exact ordered hab h he
    · exact ordered hab.symm h he.symm

/-- Main theorem. -/
theorem diag_succ (hθ : ℵ₀ ≤ θ) :
    ∃ (V : Type u) (G : SimpleGraph V), chromaticCardinal G = Order.succ θ ∧
      ∀ H : G.Subgraph, H.coe.CliqueFree 3 → chromaticCardinal H.coe ≤ θ :=
  ⟨Vertex θ, host θ, host_card θ hθ, sub_card θ hθ⟩

/-- Consequence for Erdős #1175: with κ = θ⁺, the cardinal λ = κ is not a witness. -/
theorem not_witness_diag (hθ : ℵ₀ ≤ θ) :
    ¬ ∀ (V : Type u) (G : SimpleGraph V), chromaticCardinal G = Order.succ θ →
      ∃ H : G.Subgraph, H.coe.CliqueFree 3 ∧ chromaticCardinal H.coe = Order.succ θ := by
  intro h
  obtain ⟨H, hH, he⟩ := h _ (host θ) (host_card θ hθ)
  exact absurd (he ▸ sub_card θ hθ H hH) (not_le.mpr (Order.lt_succ θ))


/-! ## Proposition 3 and the least witness -/

lemma chi_le_of_coloring {V : Type u} {G : SimpleGraph V} {C : Type u} (c : G.Coloring C) :
    chromaticCardinal G ≤ #C :=
  csInf_le' ⟨C, rfl, ⟨c⟩⟩

lemma exists_coloring {V : Type u} (G : SimpleGraph V) :
    ∃ C : Type u, #C = chromaticCardinal G ∧ Nonempty (G.Coloring C) := by
  have hne : {κ : Cardinal.{u} | ∃ (C : Type u) (_ : #C = κ), Nonempty (G.Coloring C)}.Nonempty :=
    ⟨#V, V, rfl, ⟨Coloring.mk id fun h => G.ne_of_adj h⟩⟩
  obtain ⟨C, hC, hc⟩ := csInf_mem hne
  exact ⟨C, hC, hc⟩

lemma chi_mono {V W : Type u} {G : SimpleGraph V} {G' : SimpleGraph W} (f : G' →g G) :
    chromaticCardinal G' ≤ chromaticCardinal G := by
  obtain ⟨C, hC, ⟨c⟩⟩ := exists_coloring G
  rw [← hC]
  exact chi_le_of_coloring (c.comp f)

/-- Disjoint union of a family of graphs. -/
def sigmaGraph {I : Type u} (V : I → Type u) (G : ∀ i, SimpleGraph (V i)) :
    SimpleGraph (Σ i, V i) where
  Adj a b := ∃ i, ∃ x y : V i, a = ⟨i, x⟩ ∧ b = ⟨i, y⟩ ∧ (G i).Adj x y
  symm := ⟨fun _ _ ⟨i, x, y, ha, hb, h⟩ => ⟨i, y, x, hb, ha, h.symm⟩⟩
  loopless := ⟨fun a ⟨i, x, y, ha, hb, h⟩ => by
    subst ha
    obtain ⟨-, hxy⟩ := Sigma.mk.inj_iff.mp hb
    exact (G i).loopless.irrefl x (eq_of_heq hxy ▸ h)⟩

section
variable {I : Type u} {V : I → Type u} {G : ∀ i, SimpleGraph (V i)}

lemma sigma_adj_mk {i : I} {x y : V i} :
    (sigmaGraph V G).Adj ⟨i, x⟩ ⟨i, y⟩ ↔ (G i).Adj x y := by
  constructor
  · rintro ⟨j, x', y', hx, hy, h⟩
    obtain ⟨rfl, hx'⟩ := Sigma.mk.inj_iff.mp hx
    obtain ⟨-, hy'⟩ := Sigma.mk.inj_iff.mp hy
    rw [eq_of_heq hx', eq_of_heq hy']
    exact h
  · intro h
    exact ⟨i, x, y, rfl, rfl, h⟩

/-- Inclusion of a component. -/
def incl (i : I) : G i →g sigmaGraph V G where
  toFun x := ⟨i, x⟩
  map_rel' h := sigma_adj_mk.mpr h

/-- Colourings of the components into a common type colour the union. -/
def sigmaColoring {C : Type u} (c : ∀ i, (G i).Coloring C) : (sigmaGraph V G).Coloring C :=
  Coloring.mk (fun a => c a.1 a.2) (by
    rintro a b ⟨i, x, y, rfl, rfl, h⟩
    exact (c i).valid h)

end

/-- `λ'` is a witness for `κ` in Erdős #1175. -/
def IsWitness (κ lam : Cardinal.{u}) : Prop :=
  ∀ (V : Type u) (G : SimpleGraph V), chromaticCardinal G = lam →
    ∃ H : G.Subgraph, H.coe.CliqueFree 3 ∧ chromaticCardinal H.coe = κ

/-- The component of a subgraph of a disjoint union. -/
def compSub {I : Type u} {V : I → Type u} {G : ∀ i, SimpleGraph (V i)}
    (H : (sigmaGraph V G).Subgraph) (i : I) : (G i).Subgraph where
  verts := {x | (⟨i, x⟩ : Σ i, V i) ∈ H.verts}
  Adj x y := H.Adj ⟨i, x⟩ ⟨i, y⟩
  adj_sub h := sigma_adj_mk.mp (H.adj_sub h)
  edge_vert h := H.edge_vert h
  symm := ⟨fun _ _ h => H.symm.symm _ _ h⟩

/-- The component embeds in the subgraph. -/
def compEmb {I : Type u} {V : I → Type u} {G : ∀ i, SimpleGraph (V i)}
    (H : (sigmaGraph V G).Subgraph) (i : I) : (compSub H i).coe ↪g H.coe where
  toFun x := ⟨⟨i, x.1⟩, x.2⟩
  inj' := by
    rintro ⟨x, hx⟩ ⟨y, hy⟩ h
    have h1 : (⟨i, x⟩ : Σ i, V i) = ⟨i, y⟩ := congrArg Subtype.val h
    exact Subtype.ext (eq_of_heq (Sigma.mk.inj_iff.mp h1).2)
  map_rel_iff' := Iff.rfl

/-- Proposition 3: for `κ = θ⁺`, a limit cardinal that is a limit of non-witnesses is itself a
non-witness (disjoint union of counterexamples). -/
theorem limit_nonwitness (θ : Cardinal.{u}) {lam : Cardinal.{u}}
    (hlim : Order.IsSuccLimit lam)
    (hcof : ∀ μ < lam, ∃ ν, μ ≤ ν ∧ ν < lam ∧ ¬ IsWitness (Order.succ θ) ν) :
    ¬ IsWitness (Order.succ θ) lam := by
  classical
  let I : Type u := lam.ord.ToType
  have hI : #I = lam := mk_ord_toType lam
  let μ : I → Cardinal.{u} := fun i => (Ordinal.typein (α := I) (· < ·) i).card
  have hμ : ∀ i, μ i < lam := fun i => Cardinal.lt_ord.mp (Ordinal.typein_lt_self i)
  have hc : ∀ i : I, ∃ ν, μ i ≤ ν ∧ ν < lam ∧ ¬ IsWitness (Order.succ θ) ν :=
    fun i => hcof _ (hμ i)
  choose ν hμν hνlam hνW using hc
  have hG : ∀ i, ∃ (V : Type u) (G : SimpleGraph V), chromaticCardinal G = ν i ∧
      ∀ H : G.Subgraph, H.coe.CliqueFree 3 → chromaticCardinal H.coe ≠ Order.succ θ := by
    intro i
    have := hνW i
    unfold IsWitness at this
    push Not at this
    exact this
  choose V G hGχ hGH using hG
  intro hW
  have hχ : chromaticCardinal (sigmaGraph V G) = lam := by
    apply le_antisymm
    · have hcol : ∀ i, Nonempty ((G i).Coloring I) := by
        intro i
        obtain ⟨C, hC, ⟨c⟩⟩ := exists_coloring (G i)
        have hle : #C ≤ #I := by rw [hC, hGχ i, hI]; exact (hνlam i).le
        obtain ⟨e⟩ := (Cardinal.le_def C I).mp hle
        exact ⟨(Embedding.completeGraph e).toHom.comp c⟩
      have := chi_le_of_coloring (sigmaColoring (fun i => (hcol i).some))
      rwa [hI] at this
    · by_contra! hlt
      have hsm : Order.succ (chromaticCardinal (sigmaGraph V G)) < lam := hlim.succ_lt hlt
      have hord : (Order.succ (chromaticCardinal (sigmaGraph V G))).ord < lam.ord :=
        Cardinal.ord_lt_ord.mpr hsm
      let i : I := Ordinal.enum (α := I) (· < ·)
        ⟨(Order.succ (chromaticCardinal (sigmaGraph V G))).ord, by simpa [I] using hord⟩
      have hμi : μ i = Order.succ (chromaticCardinal (sigmaGraph V G)) := by
        show (Ordinal.typein (α := I) (· < ·) i).card = _
        rw [Ordinal.typein_enum, Cardinal.card_ord]
      have h1 : chromaticCardinal (G i) ≤ chromaticCardinal (sigmaGraph V G) := chi_mono (incl i)
      rw [hGχ i] at h1
      have h2 := (hμν i).trans h1
      rw [hμi] at h2
      exact absurd h2 (not_le.mpr (Order.lt_succ _))
  obtain ⟨H, hH, hHχ⟩ := hW _ (sigmaGraph V G) hχ
  have hcomp : ∀ i, chromaticCardinal (compSub H i).coe ≠ Order.succ θ := fun i =>
    hGH i (compSub H i) (hH.comap (compEmb H i).isContained)
  by_cases hbig : ∃ i, Order.succ θ < chromaticCardinal (compSub H i).coe
  · obtain ⟨i, hi⟩ := hbig
    have := chi_mono (compEmb H i).toHom
    exact absurd hHχ (ne_of_gt (hi.trans_le this))
  · push Not at hbig
    have hsmall : ∀ i, chromaticCardinal (compSub H i).coe ≤ θ := fun i =>
      Order.lt_succ_iff.mp (lt_of_le_of_ne (hbig i) (hcomp i))
    have hcol : ∀ i, Nonempty ((compSub H i).coe.Coloring θ.out) := by
      intro i
      obtain ⟨C, hC, ⟨c⟩⟩ := exists_coloring (compSub H i).coe
      have hle : #C ≤ #θ.out := by rw [hC, Cardinal.mk_out]; exact hsmall i
      obtain ⟨e⟩ := (Cardinal.le_def C θ.out).mp hle
      exact ⟨(Embedding.completeGraph e).toHom.comp c⟩
    let c : ∀ i, (compSub H i).coe.Coloring θ.out := fun i => (hcol i).some
    let col : H.coe.Coloring θ.out := Coloring.mk
      (fun v => c v.1.1 ⟨v.1.2, v.2⟩) (by
        rintro ⟨⟨j, x⟩, hx⟩ ⟨⟨k, y⟩, hy⟩ hadj
        obtain ⟨l, x', y', h1, h2, -⟩ := H.adj_sub hadj
        obtain ⟨hjl, -⟩ := Sigma.mk.inj_iff.mp h1
        obtain ⟨hkl, -⟩ := Sigma.mk.inj_iff.mp h2
        subst hjl
        subst hkl
        exact (c _).valid hadj)
    have hle := chi_le_of_coloring col
    rw [Cardinal.mk_out] at hle
    exact absurd hHχ (ne_of_lt (hle.trans_lt (Order.lt_succ θ)))


/-- A cardinal below `κ` is never a witness: take the complete graph. -/
lemma small_nonwitness {κ lam : Cardinal.{u}} (h : lam < κ) : ¬ IsWitness κ lam := by
  intro hW
  let C : Type u := lam.out
  have hχ : chromaticCardinal (⊤ : SimpleGraph C) = lam := by
    apply le_antisymm
    · have := chi_le_of_coloring (Coloring.mk (G := (⊤ : SimpleGraph C)) id (fun h => h))
      rwa [Cardinal.mk_out] at this
    · obtain ⟨D, hD, ⟨c⟩⟩ := exists_coloring (⊤ : SimpleGraph C)
      rw [← hD, ← Cardinal.mk_out lam]
      exact Cardinal.mk_le_of_injective (f := c) fun x y hxy => by
        by_contra hne
        exact c.valid ((top_adj x y).mpr hne) hxy
  obtain ⟨H, -, hHχ⟩ := hW C ⊤ hχ
  have := chi_mono H.hom
  rw [hHχ, hχ] at this
  exact absurd this (not_le.mpr h)

/-- Final corollary: for `κ = θ⁺`, the least witness, if any, is a successor cardinal `≥ κ⁺`. -/
theorem least_witness (hθ : ℵ₀ ≤ θ) {lam : Cardinal.{u}}
    (hW : IsWitness (Order.succ θ) lam)
    (hmin : ∀ μ < lam, ¬ IsWitness (Order.succ θ) μ) :
    Order.succ (Order.succ θ) ≤ lam ∧ ¬ Order.IsSuccLimit lam := by
  refine ⟨Order.succ_le_of_lt ?_, fun hlim => ?_⟩
  · rcases lt_trichotomy lam (Order.succ θ) with h | h | h
    · exact absurd hW (small_nonwitness h)
    · exact absurd (h ▸ hW) (not_witness_diag θ hθ)
    · exact h
  · exact limit_nonwitness θ hlim (fun μ hμ => ⟨μ, le_rfl, hμ, hmin μ hμ⟩) hW

end Erdos1175Succ

#print axioms Erdos1175Succ.diag_succ
#print axioms Erdos1175Succ.not_witness_diag
#print axioms Erdos1175Succ.limit_nonwitness
#print axioms Erdos1175Succ.least_witness
