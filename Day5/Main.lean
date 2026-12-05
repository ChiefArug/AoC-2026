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

def Button.eval (this : Button) (value : Nat) := match this with
  | append (v) => if value == 0 then v else value * 10 + v
  | multiply (v : Nat) => v*value
  | divide (v : Nat) => value/v
  | replace (a: Nat) (b: Nat) => (value.repr.replace a.repr b.repr).toNat!
  | octal => (String.ofList (Nat.toDigits 8 value)).toNat!
  | backspace =>
    let value := value.repr
    let str := (value.slice value.startPos value.endPos.prev! (by simp))
    if str.isEmpty then 0 else str.toNat!
  | noop => value

def fileStream (filename : System.FilePath) : IO IO.FS.Stream := do
  let fileExists ← filename.pathExists
  if not fileExists then
    panic s!"File not found: {filename}"
  else
    let handle ← IO.FS.Handle.mk filename IO.FS.Mode.read
    pure (IO.FS.Stream.ofHandle handle)

def day5: IO Unit :=  do
  let input : String ← (← fileStream "input.txt").getLine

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

  let mut input: List (Fin 10000) := [0]
  let mut out: Vector Bool 10000 := Vector.replicate 10000 false

  while !input.isEmpty do
    for e in input do
      out := out.set e true
    input := List.reduceOption (input.flatMap λ value => buttons.map λ button =>
      let n: Nat := button.eval value
      if h : n < 10000 then
        if out[n] then none
        else some (Fin.mk n h)
      else none
    )


  let sum := (out.mapIdx λ i e => if e then some i else none).toList.reduceOption.sum

  -- out := out.mergeSort
  -- IO.println out
  IO.println sum

def main : IO Unit := day5

--#time #eval day5
