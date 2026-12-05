def input : String := "[9] [*9] [/2] [1->9] [oct] [bksp]"

inductive Button where
  | append (v : Nat)
  | multiply (v : Nat)
  | divide (v : Nat)
  | replace (a: Nat) (b: Nat)
  | octal
  | backspace
  | noop

def Button.toString := (match · with
  | append (v) => s!"(+{v})"
  | multiply (v : Nat) => s!"(*{v})"
  | divide (v : Nat) => s!"(/{v})"
  | replace (a: Nat) (b: Nat) => s!"({a}->{b})"
  | octal => "(octal)"
  | backspace => "(backspace)"
  | noop => "(noop)"
)

instance : ToString Button where toString := Button.toString
instance : Inhabited Button where default := Button.append 10

def Button.eval (this : Button) (value : String) := match this with
  | append (v) => if value.all "0" then s!"{v}" else s!"{value}{v}"
  | multiply (v : Nat) => s!"{v*value.toNat!}"
  | divide (v : Nat) => s!"{value.toNat!/v}"
  | replace (a: Nat) (b: Nat) => value.replace a.repr b.repr
  | octal => String.ofList (Nat.toDigits 8 value.toNat!)
  | backspace =>
    let str := (value.slice value.startPos value.endPos.prev! (by simp))
    if str.isEmpty then "0" else str.toString
  | noop => value


def _removeDuplicates (sorted : List Nat) :=
  match sorted with
    | a :: b :: rest => if a == b then _removeDuplicates (a :: rest) else a :: _removeDuplicates (b :: rest)
    | l => l

def removeDuplicates (list : List Nat) :=
  let sorted := list.mergeSort
  _removeDuplicates sorted

def day5: IO Unit :=  do

  let buttons := input.split ' '
  let buttons := buttons.map (·.dropPrefix '[')
  let buttons := buttons.map (·.dropSuffix ']')

  let buttons := buttons.map λ b =>
    if b.beq "oct" then Button.octal else
    if b.beq "bksp" then Button.backspace else
    match b.skipPrefix? '*' with
      | some (pos) => Button.multiply (b.slice pos b.endPos (by simp)).toNat!
      | none => match b.skipPrefix? '/' with
        | some (pos) => Button.divide (b.slice pos b.endPos (by simp)).toNat!
        | none => match (b.split "->").toStringList with
          | f :: (t :: [])  => Button.replace (f.slice f.startPos f.endPos (by simp)).toNat! (t.slice t.startPos t.endPos (by simp)).toNat!
          | [a] => Button.append a.toNat!
          | unk => panic s!"unrecognised button type {unk}"

  let buttons := Button.noop :: buttons.toList

  let firstRound := removeDuplicates (buttons.map λ button => (button.eval "0").toNat!)
  let secondRound := removeDuplicates (firstRound.flatMap λ value => buttons.map λ button => (button.eval value.repr).toNat!)
  let thirdRound := removeDuplicates (secondRound.flatMap λ value => buttons.map λ button => (button.eval value.repr).toNat!)
  IO.println thirdRound.sum


def main : IO Unit := day5

#time #eval day5
