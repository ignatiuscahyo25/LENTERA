# Lentera SOS

This project uses the Lentera SOS design system in `lentera-design/`.

Before building or changing any UI:
1. Read `lentera-design/BRAND.md`, especially sections 4 (colour), 7 (voice) and 9 (building).
2. Read the component notes in `lentera-design/components/` for anything you use.
3. Start from `lentera-design/examples/sos-screen.html` for new SOS screens.

Rules:
- Light mode only. No dark theme, no `prefers-color-scheme: dark`, keep `<meta name="color-scheme" content="light">`.
- Style only with `tokens.css` variables and `components.css` `lt-` classes. Never hard-code hex colours, pixel spacing or font stacks.
- One red `lt-btn-sos` per screen. Body text 17px minimum. Touch targets 48px minimum, 64px for SOS.
- The captive portal and lentera-sos.com run offline from the hotspot device: inline the CSS, load no Google Fonts or CDNs, keep each page under 60 KB.
- UI copy in Bahasa Indonesia, formal "Anda", short imperative sentences, uppercase verb-first button labels. No emoji, no exclamation marks.
- Batik motifs: only the parang `MotifStrip` in the SOS flow. Never put text on a motif.
