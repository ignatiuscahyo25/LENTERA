# VictimStepper

Big minus and plus buttons around a large number for Jumlah orang / korban. Replaces a bare number field: people under stress mistype on tiny keyboards, and a stepper works with one thumb.

- Markup: `<div class="lt-stepper"><button aria-label="Kurangi">−</button><input type="number" inputmode="numeric" min="1" value="4" aria-label="Jumlah korban"><button aria-label="Tambah">+</button></div>`.
- Starts at 1, never 0. Typing directly still works.
- Label above it in body-strong: Jumlah orang yang butuh bantuan.
