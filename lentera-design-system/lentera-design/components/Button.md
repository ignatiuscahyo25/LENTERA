# Button

Full-width, uppercase, verb-first buttons sized for shaking hands. **SOS** (secang red, 64px tall) appears once per screen for the action the screen exists for: KIRIM SOS, PERBARUI LAPORAN. **Secondary** (tarum indigo, 56px) is for support actions: SALIN ALAMAT, PERBARUI JUMLAH KORBAN. **Done** (daun soft) replaces a button after it succeeds, with a check and past tense: ✔ ALAMAT DISALIN.

- Markup: `<button class="lt-btn lt-btn-sos">KIRIM SOS</button>`. Add `is-busy` plus `disabled` while sending, and change the label to MENGIRIM…
- Never two red buttons on one screen. Never a red button for a non-emergency action.
- Labels are Bahasa Indonesia, uppercase, 1 to 3 words.
- The consumer provides the click handler; the class only styles.
