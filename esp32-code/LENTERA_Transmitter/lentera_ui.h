// LENTERA phone UI: design tokens, mark and page templates.
// Self-contained pages only (no fonts, CDNs or extra requests): the HTTPS server
// has 2 sockets and the network is offline. See the plan "peppy-wishing-nest".
#pragma once

// ---------------------------------------------------------------------------
// Design tokens (light + dark) and shared components.
// Brand: lantern amber. SOS red is reserved for the send action and errors.
// ---------------------------------------------------------------------------
#define LENTERA_UI_CSS \
":root{--bg:#F7F7F5;--surface:#FFF;--surface-2:#F0EFEC;--border:#E3E1DC;--text:#14161A;--text-2:#5B606A;--text-3:#8A8F98;" \
"--brand:#E8A317;--brand-ink:#3A2A00;--sos:#D7263D;--sos-ink:#FFF;--ok:#1F9D55;--warn:#C77700;--info:#2563EB;" \
"--font:-apple-system,BlinkMacSystemFont,'Segoe UI',Roboto,'Noto Sans',sans-serif;--mono:ui-monospace,SFMono-Regular,Menlo,monospace;" \
"--r-md:12px;--r-lg:16px;--shadow:0 1px 2px rgba(20,22,26,.06),0 8px 24px rgba(20,22,26,.06);--tap:52px}" \
"@media (prefers-color-scheme:dark){:root{--bg:#0E0F12;--surface:#16181D;--surface-2:#1E2128;--border:#2A2E37;--text:#F2F3F5;" \
"--text-2:#A6ACB8;--text-3:#727885;--brand:#F2B33D;--brand-ink:#1A1300;--sos:#F04458;--ok:#34C77B;--warn:#F0A23A;--info:#5B8DEF;--shadow:none}}" \
"*{box-sizing:border-box}html{-webkit-text-size-adjust:100%}" \
"body{margin:0;background:var(--bg);color:var(--text);font:16px/1.45 var(--font);padding:24px 16px 40px}" \
".wrap{max-width:420px;margin:0 auto}" \
".brand{display:flex;align-items:center;gap:10px;margin:0 0 24px}" \
".brand svg{width:32px;height:32px;flex:none}.brand b{font-size:15px;letter-spacing:.08em;font-weight:650}" \
".step{display:inline-block;font-size:12px;font-weight:600;color:var(--text-2);background:var(--surface-2);border-radius:999px;padding:4px 10px;margin:0 0 12px}" \
"h1{font-size:28px;line-height:1.2;margin:0 0 8px;letter-spacing:-.01em}" \
".lead{color:var(--text-2);margin:0 0 24px}" \
".card{background:var(--surface);border:1px solid var(--border);border-radius:var(--r-lg);box-shadow:var(--shadow);padding:20px;margin:0 0 16px}" \
".btn{display:flex;align-items:center;justify-content:center;gap:8px;width:100%;min-height:var(--tap);border:0;border-radius:var(--r-md);" \
"font:700 17px var(--font);cursor:pointer;-webkit-tap-highlight-color:transparent;text-decoration:none}" \
".btn-brand{background:var(--brand);color:var(--brand-ink)}.btn-sos{background:var(--sos);color:var(--sos-ink)}" \
".btn:active{transform:scale(.99)}.btn.done{background:var(--ok);color:#fff}" \
".addr{display:block;margin:14px 0 0;padding:12px;border-radius:var(--r-md);background:var(--surface-2);text-align:center;" \
"font:600 18px var(--mono);letter-spacing:.01em;-webkit-user-select:all;user-select:all;word-break:break-all}" \
".hint{font-size:13px;color:var(--text-3);text-align:center;margin:8px 0 0}" \
".steps{list-style:none;margin:0;padding:0;counter-reset:s}" \
".steps li{position:relative;padding:0 0 16px 44px;counter-increment:s}.steps li:last-child{padding-bottom:0}" \
".steps li:before{content:counter(s);position:absolute;left:0;top:0;width:28px;height:28px;border-radius:50%;" \
"background:var(--surface-2);color:var(--text);font-weight:700;font-size:14px;display:flex;align-items:center;justify-content:center}" \
".steps b{display:block}.steps span{color:var(--text-2);font-size:14px}" \
".note{display:flex;gap:10px;align-items:flex-start;font-size:14px;color:var(--text-2);border-left:3px solid var(--warn);padding:2px 0 2px 12px;margin:0 0 16px}" \
".chip{display:inline-flex;align-items:center;gap:6px;font-size:13px;font-weight:600}.chip:before{content:'';width:8px;height:8px;border-radius:50%;background:currentColor}" \
".ok{color:var(--ok)}.warn{color:var(--warn)}.info{color:var(--info)}.err{color:var(--sos)}" \
"details{font-size:14px;color:var(--text-2)}summary{cursor:pointer;font-weight:600;color:var(--text)}details p{margin:8px 0 0}"

// Lantern mark: rounded lantern body, handle and flame. ~500 bytes, inline.
#define LENTERA_MARK_SVG \
"<svg viewBox='0 0 32 32' aria-hidden='true'><rect width='32' height='32' rx='9' style='fill:var(--brand)'/>" \
"<g style='stroke:var(--brand-ink);fill:none' stroke-width='1.8' stroke-linecap='round'>" \
"<path d='M12.5 8.5h7M14 8.5V7a2 2 0 0 1 4 0v1.5'/><rect x='10' y='10.5' width='12' height='14' rx='4'/></g>" \
"<path d='M16 14.2c1.7 1.6 2.4 2.9 2.4 4.1a2.4 2.4 0 0 1-4.8 0c0-1.2.7-2.5 2.4-4.1z' style='fill:var(--brand-ink)'/></svg>"

// ---------------------------------------------------------------------------
// Captive-portal page (shown inside the iOS/Android WiFi popup).
// iOS cannot open Safari or use GPS from the popup (verified on iOS 18.7), so
// the page's single job is: copy the link, then paste it into a full browser.
// ---------------------------------------------------------------------------
static const char LENTERA_PORTAL_PAGE[] PROGMEM =
"<!DOCTYPE html><html lang='id'><head><meta charset='utf-8'>"
"<meta name='viewport' content='width=device-width,initial-scale=1'>"
"<meta name='color-scheme' content='light dark'><link rel='icon' href='data:,'>"
"<title>LENTERA SOS</title><style>" LENTERA_UI_CSS "</style></head><body><main class='wrap'>"
"<div class='brand'>" LENTERA_MARK_SVG "<b>LENTERA</b></div>"
"<span class='step'>Langkah 1 dari 2</span>"
"<h1>Minta bantuan</h1>"
"<p class='lead'>Anda terhubung ke jaringan darurat. Buka halaman bantuan di browser agar lokasi GPS Anda ikut terkirim.</p>"
"<div class='card'>"
"<button id='copy' class='btn btn-brand' type='button'>Ketuk untuk salin tautan</button>"
"<span class='addr' id='addr'>lentera-sos.com</span>"
"<p class='hint' id='hint'>Jika tombol tidak bekerja, ketik alamat di atas.</p>"
"</div>"
"<div class='card'><ol class='steps'>"
"<li><b>Salin tautan</b><span>Ketuk tombol kuning di atas.</span></li>"
"<li><b>Tutup jendela ini</b><span>Ketuk <i>Batal</i> atau <i>Selesai</i>, lalu pilih <i>Gunakan tanpa Internet</i> agar tetap terhubung.</span></li>"
"<li><b>Tempel di browser</b><span>Buka Safari atau Chrome, ketuk kolom alamat, tempel, lalu buka.</span></li>"
"</ol></div>"
"<p class='note'>Tetap terhubung ke Wi-Fi <b>LENTERA-SOS</b> sampai laporan Anda diterima posko.</p>"
"<details><summary>Ada masalah?</summary>"
"<p>Jika muncul peringatan keamanan, pastikan tanggal dan jam di HP benar.</p>"
"<p>Jika halaman tidak terbuka, matikan data seluler sementara lalu coba lagi.</p></details>"
"</main><script>"
"var U='https://lentera-sos.com/',b=document.getElementById('copy'),h=document.getElementById('hint');"
"function log(e){try{new Image().src='/handoff-log?m=copy&e='+e+'&_='+Date.now()}catch(x){}}"
"function done(){b.textContent='\\u2713 Tautan tersalin';b.classList.add('done');"
"h.textContent='Sekarang tutup jendela ini dan tempel di Safari atau Chrome.';log('ok')}"
"function fail(){h.textContent='Salin otomatis gagal. Ketik lentera-sos.com di browser.';log('fail')}"
"b.addEventListener('click',function(){var t=document.createElement('textarea');t.value=U;t.setAttribute('readonly','');"
"t.style.position='fixed';t.style.top='0';t.style.opacity='0';document.body.appendChild(t);t.focus();t.select();t.setSelectionRange(0,U.length);"
"var ok=false;try{ok=document.execCommand('copy')}catch(x){}document.body.removeChild(t);"
"if(ok){done();return}if(navigator.clipboard&&navigator.clipboard.writeText){navigator.clipboard.writeText(U).then(done,fail)}else fail()});"
"log('shown');"
"</script></body></html>";
