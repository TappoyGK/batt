# 数値の照合用データ

`check_integers.py`、`check_resolution.py`、`check_precision.py` が読み取るテスト入力。各ブロックは宣言や本体の抜粋で、ここに現れる関数名や丸め方を wheel の仕様に含めない。

## 商と余り、値の有無

```wheel
fn divRem(a: ℤ, b: ℤ): (ℤ, ℕ)
    pre b ≠ 0
    failed ⇔ false
    post match result {
        (q, r) ↦ a = b × q + r ∧ r < max(b, −b)
    }
```

```wheel
fn share(total: ℕ, people: ℕ): (ℕ, ℕ) or none
    defined ⇔ people > 0
    failed ⇔ false
    post match result {
        (q, r) ↦ total = people × q + r ∧ r < people
    }
```

```wheel
impl fn share(total: ℕ, people: ℕ): (ℕ, ℕ) or none {
    if people = 0 then none
    else
        let (q: ℤ, r: ℕ) ≔ divRem(total, people)
        (q, r)
}
```

## 丸めの契約とモジュールの参照

```wheel
fn edge(width: ℕ, i: ℕ, parts: ℕ): ℕ
    pre parts > 0 ∧ i ≤ parts
    failed ⇔ false
    post result = round(width × i ÷ parts)
```

```wheel
fn round(x: ℚ): ℤ
    failed ⇔ false
    post abs(x − result) ≤ 0.5
    post abs(x − result) = 0.5 ⇒ even(result)

fn snap(x: ℚ, step: ℚ): ℚ
    pre step > 0.0
    failed ⇔ false
    post result = step × round(x ÷ step)
```

```wheel
impl fn snap(x: ℚ, step: ℚ): ℚ {
    step × round(x ÷ step)
}
```

```wheel
use rounding as r

type Offset ≔ { x ∈ Position | −300.0 ≤ x ∧ x ≤ 300.0 }

fn midpoint(a: Offset, b: Offset): Offset
    failed ⇔ false
    post result = r.snap((a + b) ÷ 2, 0.01)
```

```wheel
use rounding as r

impl fn midpoint(a: Offset, b: Offset): Offset {
    r.snap((a + b) ÷ 2, 0.01)
}
```

## 誤差と比較

```wheel
fn decay(v: ℚ): ℚ
    failed ⇔ false
    post abs(result − v × 0.99) ≤ 0.0001
```

```wheel
impl fn decay(v: ℚ): ℚ {
    snap(v × 0.99, 0.0002)
}
```

```wheel
fn position(n: ℕ): ℚ
    failed ⇔ false
    post abs(result − 100.0 × (1.0 − pow(0.99, n))) ≤ 0.01
```

```wheel
impl fn position(n: ℕ): ℚ {
    snap(100.0 × (1.0 − pow(0.99, n)), 0.02)
}
```

```wheel
type Radius ≔ { r ∈ ℚ | r ≥ 0.0 }

record Estimate {
    value: ℚ
    error: Radius
}

fn below(x: Estimate, limit: ℚ): Bool or none
    defined ⇔ x.value + x.error < limit ∨ x.value − x.error ≥ limit
    failed ⇔ false
    post result = (x.value + x.error < limit)
```
