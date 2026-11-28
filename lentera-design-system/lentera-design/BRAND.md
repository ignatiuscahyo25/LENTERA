# Lentera SOS

**Cahaya saat semuanya gelap.** A light when everything goes dark.

Lentera SOS is an off-grid emergency reporting system for Indonesian disasters. A LENTERA device broadcasts a Wi-Fi hotspot (`LENTERA-SOS`). Survivors join it, a captive portal sends them to `lentera-sos.com`, and they send an SOS with their GPS location and the number of people who need help to the nearest **posko** (rescue post). No cellular network required. Once the report is in, the app asks them to disconnect so the next person can get on.

This brand book is the source of truth for anyone building Lentera screens, the posko dashboard, printed signage or promotional material. If you are an agent, read **Building with this system** first, then the tokens and component cards.

---

## 1. The idea

*Lentera* means lantern. Before electricity, the *pelita* and *lentera* were what you carried into the dark to find people and be found. That is exactly the job of this product: be the one light someone can walk toward.

The brand borrows from three Indonesian traditions, each chosen because its meaning matches a job the app does, not as decoration.

| Source | Traditional meaning | What it does in Lentera |
| --- | --- | --- |
| **Truntum** batik (Surakarta) | From *nuntun*, to guide. Created by Kanjeng Ratu Kencana after watching a star-filled night sky. Loyalty and love that grows stronger. | The star field on the app icon, splash screen and empty states. *Lentera menuntun*: Lentera guides. |
| **Mega mendung** batik (Cirebon) | Mendung means overcast and stands for patience and staying calm in emotional moments. The clouds are drawn flat and horizontal because they shield the people beneath them. | Calm, layered indigo bands for the posko dashboard header and posters. The brand stays patient while the user is not. |
| **Parang** batik (Yogyakarta, Surakarta) | Unbroken 45° diagonals, like waves on rock. Strong will, determination and bonds that do not break, whether family ties or shared effort. | The 8px motif strip on the SOS card. The thread that ties every survivor to the posko. |
| **Kawung** batik | Four palm-fruit petals around a centre. Purity, wisdom, and a hope that the wearer brings good to the people around them. | Print and merchandise pattern. Never in the SOS flow. |
| **Gotong royong** | Mutual cooperation and community-centred collective action. | The disconnect step (*Bantu korban lain terhubung*) and every line that reminds people others are waiting too. |
| **Pewarna alam** (natural dyes) | Red from morinda and sappan for vitality, strength and courage. Indigo blue for tranquillity and protection. Ochre for sustenance. Mud black over indigo. | The entire colour palette. Every colour token is named after its dye. |

### What we are not
Not a batik shop, not a tourism brand, not wayang illustrations. Lentera serves people on the worst day of their life, on a cracked phone, maybe at night. Culture lives in the **palette, the names and the quiet details**. The SOS flow itself is plain, loud and fast.

---

## 2. Principles

1. **Terang dulu, indah kemudian.** Clear first, beautiful second. If a motif, colour or animation costs a second of comprehension, remove it.
2. **Satu layar, satu tugas.** One screen, one job, one red button.
3. **Jangan biarkan orang menebak.** Never leave people guessing. Every screen says what happened and what to do next.
4. **Gotong royong.** Remind people others need the network too, warmly, never as a scold.
5. **Bekerja tanpa internet.** Everything the SOS flow needs ships inside the page. No web fonts, no CDNs, no images over the network.

---

## 3. Logo

The mark is a lantern whose wick is an exclamation mark: light and alarm in one shape. It is drawn from a ring, a trapezoid cap, a rounded body (radius-lg proportions) and a base.

| Asset | Use |
| --- | --- |
| `lentera-mark-secang.svg` | Default mark on light surfaces. Secang red with a white wick. |
| `lentera-mark-tarum.svg` | One-colour use: print, stamps, low-ink or official co-branding with BNPB/BPBD. |
| `lentera-app-icon.svg` | Home-screen and favicon. The lantern lit in kunyit on the truntum night. |
| `lentera-lockup.svg` | Horizontal lockup. LENTERA in ink, SOS in secang, Plus Jakarta Sans ExtraBold. |

Rules: keep clear space equal to the cap height on every side. Minimum size 24px for the mark, 120px wide for the lockup. Never outline, rotate, add a glow filter, or place the red mark on a red or busy background. On indigo, photographic or busy backgrounds use the app icon, which carries its own indigo tile.

---

## 4. Colour

Every colour comes from a traditional Indonesian dye and keeps its Indonesian name in the token. **Lentera is light mode only.** One theme, on kapas (raw cotton) off-white, everywhere: captive portal, lentera-sos.com and the posko dashboard. Do not build a dark mode, do not follow `prefers-color-scheme`, and set `<meta name="color-scheme" content="light">` so browsers don't auto-darken the pages. One look means rescuers, volunteers and survivors always see the same screen when they compare phones.

| Token | Dye source | Role |
| --- | --- | --- |
| `secang` | Secang, sappanwood heartwood (*Caesalpinia sappan*). Red is sacred: energy, life, courage. | SOS action, logo. One per screen. |
| `secang-pressed` | Mengkudu, morinda root (*Morinda citrifolia*). Red-brown, vitality and strength. | Pressed state. |
| `tarum` | Tarum, indigo (*Indigofera*). Tranquillity and protection. | Secondary actions, focus, the night. |
| `kunyit` | Turmeric and ochre. Sustenance, warmth. | Lantern glow, pending, truntum stars. |
| `daun` | Cetapang leaves (*Terminalia catappa*), golden to mossy green. | Success. |
| `soga` | Soga bark, the brown of keraton batik. Human nature and dignity. | Brand world: dashboard, print, motifs. |
| `ink` | Tingi mangrove bark and mud black. | Text. |
| `surface` | Kapas, undyed raw cotton. | Backgrounds. |

**Proportion in the SOS flow:** surface 70%, surface-raised 20%, ink text, one secang button, everything else under 5%. Soga and kawung belong to print and the posko dashboard, not to victims' screens.

**Accessibility:** every text pair in the tokens is checked at 4.5:1 or better (most are 7:1). Control borders and the focus ring are 3:1 or better. Status is never colour alone: every state also has a word and a dot or icon. Red and green are never the only difference between two states.

---

## 5. Typography

**Plus Jakarta Sans** by Gumpita Rahayu of Tokotype, an Indonesian foundry. It was commissioned for the Jakarta Provincial Government's +Jakarta City of Collaboration identity in 2020 and released under the SIL Open Font License. A city typeface about collaboration is the right voice for a gotong royong product. Weights 400 to 800.

**JetBrains Mono** (or the system monospace) for coordinates and report IDs, so digits line up and can be read aloud.

**Offline rule:** the captive portal and lentera-sos.com must not request Google Fonts. Either self-host a Latin-subset woff2 of Plus Jakarta Sans 700 and 800 from the device (keep it under 40 KB total), or rely on the fallback stack, which is part of the token: `system-ui, -apple-system, "Segoe UI", Roboto, "Noto Sans"`. The layout must look right in the fallback. The posko dashboard and marketing can load the full family.

Scale (Screen group): display 30/36 ExtraBold uppercase for results, title 26/32, heading 19/26, **body 17/26 minimum for any instruction**, caption 15/22, label 14/20 uppercase, button 18/24 ExtraBold uppercase, count 48/56 for the victim number. Never set instruction text below 17px. People read this in shock, in sunlight, with cracked screens.

---

## 6. Motifs and texture

Four SVG motifs in `assets/Motifs`, drawn as simple geometry so they weigh under 1 KB each.

- **Truntum tile**: kunyit star-flowers on deep indigo. Splash screens, app icon background, dashboard empty states.
- **Mega mendung band**: four flat indigo layers. Top of the posko dashboard, posters, the hotspot device enclosure.
- **Parang strip**: tarum and kunyit diagonals. The 8px top edge of the SOS card (`MotifStrip`). The only motif allowed in the SOS flow.
- **Kawung tile**: soga petals on kapas. Printed material, T-shirts, volunteer vests, stickers.

Do: keep motifs flat, two or three token colours, at tile sizes from the files. Treat them as edges and grounds.
Don't: put text on a motif, animate a motif, use motifs behind form fields, mix two motifs in one view, or invent "batik-style" filters and gradients. Never use a photo of a real batik cloth as a background.

---

## 7. Voice and microcopy

Bahasa Indonesia first, formal *Anda*, short sentences, imperative verbs. Plain words a grandparent in Palu or a teenager in Cianjur will both understand. Say what to do, then why, never the other way round.

| Do | Don't |
| --- | --- |
| Tekan **KIRIM SOS**. | Silakan melakukan pengiriman laporan dengan menekan tombol di bawah ini. |
| Laporan terkirim. Tim penyelamat sedang menuju. *(only if true)* | Bantuan akan segera datang! *(a promise we can't keep)* |
| Menunggu laporan diterima posko. | Status: PENDING |
| Putuskan Wi-Fi LENTERA-SOS agar korban lain bisa terhubung. | Anda harus memutus koneksi sekarang. |
| Lokasi belum ditemukan. Laporan tetap bisa dikirim. | Error: GPS timeout |

- Buttons: uppercase verb plus object, 1 to 3 words. KIRIM SOS, SALIN ALAMAT, PERBARUI LAPORAN.
- Results: uppercase past tense. SOS BERHASIL DIKIRIM.
- Never exclamation marks in instructions, never emoji, never humour, never blame.
- Be honest about state. If the posko hasn't confirmed, say Menunggu. Transparency calms people more than reassurance does.
- Offer English as a secondary language toggle. Regional languages (Jawa, Sunda, Bugis, Minang) are a roadmap item.

---

## 8. Layout and interaction

- Single column, max 440px, 16px side margin, one card per screen with 24px padding.
- Order on every form screen: connection badge, motif strip, title, one instruction, report data, input, one action.
- Touch targets: 48px minimum, 56px for secondary, 64px for SOS. Full width.
- Prefill everything the device knows (ID, GPS). The only thing a person types is the number of people, through the stepper.
- Auto-close countdowns start at 10 seconds or more and always have a way to stop them.
- No motion except a 150ms colour change on press. Honour `prefers-reduced-motion`.
- Alerts: vibration and on-screen text by default. No flashing, no sirens from the phone.
- Page budget for the captive portal: under 60 KB total including CSS and the optional font subset. It runs on a microcontroller hotspot.

---

## 9. Building with this system (Claude Code and other agents)

1. Load `tokens.css` (generated from `project/tokens.json`), then `components/bundle.css`. Both are plain CSS with no runtime.
2. Use the token custom properties (`var(--secang)`, `var(--space-5)`, `var(--tap-sos)`) and the `lt-` classes. Never paste hex values.
3. Light mode only. There is one theme and no `data-theme` switching. Add `<meta name="color-scheme" content="light">` and never write `prefers-color-scheme: dark` styles.
4. Component markup is in each component card (`components/<Name>/README.md`). `SosScreen` is the reference layout for the main form.
5. For the captive portal, inline both stylesheets into the HTML and do not load Google Fonts (section 5).
6. Write UI copy in Bahasa Indonesia following section 7. When unsure of a phrase, keep it shorter.

Open questions to confirm with the product owner before building new screens: whether English should be shown by default to foreign tourists (Bali, Lombok), and whether the posko dashboard needs a printable report view.

---

## Sources

Research gathered in the Lentera Designs NotebookLM notebook:

- [Indonesian batik patterns](https://en.wikipedia.org/wiki/Indonesian_batik_patterns), Wikipedia (kawung, parang, truntum, mega mendung, soga).
- [Batik Megamendung](https://id.wikipedia.org/wiki/Batik_Megamendung), Wikipedia bahasa Indonesia.
- [The Vibrant World of Indonesian Natural Dyes](https://naturaldyestore.com/blogs/blog/the-vibrant-world-of-indonesian-natural-dyes-10-dyes-explained), Natural Dye Store.
- [Tenun Ikat Sikka](https://www.ige.ch/fileadmin/user_upload/recht/entwicklungszusammenarbeit/Brochure_Sikka_Ikat.pdf), Swiss Federal Institute of Intellectual Property.
- Linking the Philosophy of Gotong Royong to Contemporary Indonesian Product Design, ISI Yogyakarta (SIIDEF 2024).
- [Wayang-Inspired Modern Character Design for Visual Communication](https://journal.stekom.ac.id/index.php/ijgd/article/view/2094), Nugroho and Widiastuti.
- BNPB Reveals Six Disaster Risk Mitigation Planning Patterns for Public Preparation, INP.
- iĀwhina: Towards Designing an Offline Disaster Mobile Application, ISCRAM Digital Library.
- UX Design for Crisis Situations: Lessons from the Los Angeles Wildfires, UXmatters.
- [Plus Jakarta Sans](https://github.com/tokotype/PlusJakartaSans), Tokotype on GitHub.
- The original Lentera SOS 7-screen flow (WhatsApp image, 28 Nov 2026).
