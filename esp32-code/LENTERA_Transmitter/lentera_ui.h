// LENTERA phone UI: design tokens, logo and all phone-facing pages.
// Style follows the LENTERA reference screens: navy background, white card,
// red "!" badge, red primary action, navy secondary action. Decluttered: one
// purpose per screen, internal IDs hidden, long help text removed.
// Every page is one self-contained response (no fonts, CDNs or extra requests):
// the HTTPS server has 2 sockets and the network is offline.
#pragma once

// ---------------------------------------------------------------------------
// Design tokens + components
// ---------------------------------------------------------------------------
#define LENTERA_UI_CSS \
":root{--navy:#0A2144;--navy-2:#1B3A78;--card:#FFF;--soft:#F3F5F9;--line:#E6E9EF;--ink:#0F1B33;--text-2:#5B6474;--muted:#8A93A3;" \
"--sos:#D7263D;--ok:#1F9D55;--ok-soft:#E8F6EE;--warn:#B45309;--warn-soft:#FFF4E0;--info:#1D4ED8;--info-soft:#EAF0FE;" \
"--font:-apple-system,BlinkMacSystemFont,'Segoe UI',Roboto,'Noto Sans',sans-serif}" \
"@media (prefers-color-scheme:dark){:root{--navy:#060E1F;--navy-2:#2B4A8F;--card:#111A2E;--soft:#18233D;--line:#243049;" \
"--ink:#F1F4F9;--text-2:#A9B2C3;--muted:#7D879A;--ok-soft:#0F2E1E;--warn-soft:#33270F;--info-soft:#14234A;--info:#7EA2F5;--warn:#F0A23A;--ok:#34C77B}}" \
"*{box-sizing:border-box}html{-webkit-text-size-adjust:100%}" \
"body{margin:0;min-height:100vh;background:var(--navy);color:var(--ink);font:16px/1.45 var(--font);padding:28px 16px 32px}" \
".wrap{max-width:420px;margin:0 auto}" \
".hero{text-align:center;color:#fff;margin:0 0 20px}.hero svg{display:block;width:52px;height:52px;margin:0 auto 10px}" \
".hero b{font-size:20px;font-weight:800;letter-spacing:.08em}" \
".card{background:var(--card);border-radius:20px;padding:26px 20px;box-shadow:0 12px 32px rgba(0,0,0,.25)}" \
"h1{font-size:24px;line-height:1.25;margin:0 0 6px;text-align:center}" \
".sub{text-align:center;color:var(--text-2);font-size:15px;margin:0 0 22px}" \
".center{text-align:center}" \
".chip{display:inline-flex;align-items:center;gap:8px;font-size:13px;font-weight:600;border-radius:999px;padding:7px 12px}" \
".chip:before{content:'';width:8px;height:8px;border-radius:50%;background:currentColor;flex:none}" \
".c-ok{color:var(--ok);background:var(--ok-soft)}.c-warn{color:var(--warn);background:var(--warn-soft)}.c-info{color:var(--info);background:var(--info-soft)}" \
".btn{display:flex;align-items:center;justify-content:center;width:100%;min-height:54px;border:0;border-radius:12px;" \
"font:800 16px var(--font);letter-spacing:.04em;text-transform:uppercase;text-decoration:none;cursor:pointer;-webkit-tap-highlight-color:transparent}" \
".btn:active{transform:scale(.99)}.btn:disabled{opacity:.6}" \
".btn-sos{background:var(--sos);color:#fff}.btn-navy{background:var(--navy-2);color:#fff}.btn-ok{background:var(--ok);color:#fff}" \
".addr{display:block;margin:12px 0 0;padding:11px;border-radius:10px;background:var(--soft);text-align:center;" \
"font:700 17px ui-monospace,Menlo,monospace;-webkit-user-select:all;user-select:all}" \
".steps{margin:16px 0 0;padding:14px 16px 14px 34px;border-radius:12px;background:var(--soft);font-size:14px;color:var(--text-2)}" \
".steps li{margin:0 0 6px}.steps li:last-child{margin:0}.steps b{color:var(--ink)}" \
"label{display:block;font-weight:700;font-size:15px;margin:0 0 10px}" \
".stepper{display:flex;gap:10px;margin:0 0 18px}" \
".stepper button{flex:none;width:54px;height:58px;border-radius:12px;border:1.5px solid var(--line);background:var(--soft);color:var(--ink);font:700 24px var(--font)}" \
".stepper input{flex:1;min-width:0;height:58px;border-radius:12px;border:1.5px solid var(--line);background:var(--card);color:var(--ink);" \
"font:800 26px var(--font);text-align:center;-moz-appearance:textfield}" \
".stepper input::-webkit-outer-spin-button,.stepper input::-webkit-inner-spin-button{-webkit-appearance:none;margin:0}" \
".loc{display:flex;justify-content:center;margin:0 0 20px}" \
".rows{margin:0 0 20px;border-top:1px solid var(--line)}" \
".rows div{display:flex;justify-content:space-between;gap:12px;padding:12px 0;border-bottom:1px solid var(--line);font-size:14px}" \
".rows span{color:var(--text-2)}.rows b{text-align:right}" \
".icon{display:block;width:72px;height:72px;margin:0 auto 14px}" \
".foot{text-align:center;font-size:13px;color:var(--muted);margin:16px 0 0}" \
".spin{animation:r 1s linear infinite;transform-origin:50% 50%}@keyframes r{to{transform:rotate(360deg)}}" \
".hide{display:none}"

// Red rounded badge with a white "!" (LENTERA mark).
#define LENTERA_LOGO_SVG \
"<svg viewBox='0 0 52 52' aria-hidden='true'><rect width='52' height='52' rx='13' fill='#D7263D'/>" \
"<rect x='23' y='11' width='6' height='20' rx='3' fill='#fff'/><circle cx='26' cy='39' r='3.6' fill='#fff'/></svg>"

#define LENTERA_HEAD(title) \
"<!DOCTYPE html><html lang='id'><head><meta charset='utf-8'>" \
"<meta name='viewport' content='width=device-width,initial-scale=1'>" \
"<meta name='color-scheme' content='light dark'><link rel='icon' href='data:,'>" \
"<title>" title "</title><style>" LENTERA_UI_CSS "</style></head><body><main class='wrap'>" \
"<header class='hero'>" LENTERA_LOGO_SVG "<b>LENTERA SOS</b></header>"

// Status icons (72 px): check, warning, pending spinner.
#define ICON_OK "<svg class='icon' viewBox='0 0 72 72'><circle cx='36' cy='36' r='33' fill='none' stroke='#1F9D55' stroke-width='4'/>" \
"<path d='M22 37l9 9 19-20' fill='none' stroke='#1F9D55' stroke-width='5' stroke-linecap='round' stroke-linejoin='round'/></svg>"
#define ICON_WARN "<svg class='icon' viewBox='0 0 72 72'><circle cx='36' cy='36' r='33' fill='none' stroke='#E08A00' stroke-width='4'/>" \
"<rect x='33' y='18' width='6' height='24' rx='3' fill='#E08A00'/><circle cx='36' cy='51' r='3.6' fill='#E08A00'/></svg>"
#define ICON_WAIT "<svg class='icon' viewBox='0 0 72 72'><circle cx='36' cy='36' r='33' fill='none' stroke='#E6E9EF' stroke-width='4'/>" \
"<path class='spin' d='M36 3a33 33 0 0 1 33 33' fill='none' stroke='#1B3A78' stroke-width='4' stroke-linecap='round'/></svg>"

// ---------------------------------------------------------------------------
// 1) Captive-portal page (inside the WiFi popup): copy the address, open it
//    in a full browser. iOS 18.7 test: the popup cannot open Safari or use GPS.
// ---------------------------------------------------------------------------
static const char LENTERA_PORTAL_PAGE[] PROGMEM =
LENTERA_HEAD("LENTERA SOS")
"<section class='card'>"
"<div class='center' style='margin:0 0 14px'><span class='chip c-ok'>Terhubung ke jaringan bantuan</span></div>"
"<h1>Butuh pertolongan?</h1>"
"<p class='sub'>Salin alamat di bawah, lalu buka di Safari atau Chrome untuk mengirim SOS.</p>"
"<button id='copy' class='btn btn-navy' type='button'>Salin alamat</button>"
"<span class='addr'>lentera-sos.com</span>"
"<ol id='next' class='steps hide'>"
"<li><b>Tutup jendela ini</b>, lalu pilih <b>Gunakan tanpa Internet</b>.</li>"
"<li>Buka <b>Safari</b> atau <b>Chrome</b>, tempel alamat, lalu buka.</li></ol>"
"</section>"
"<p class='foot' style='color:#C9D2E3'>Tetap terhubung ke Wi-Fi LENTERA-SOS.</p>"
"</main><script>"
"var U='https://lentera-sos.com/',b=document.getElementById('copy');"
"function log(e){try{new Image().src='/handoff-log?m=copy&e='+e+'&_='+Date.now()}catch(x){}}"
"function done(){b.textContent='\\u2713 Alamat disalin';b.className='btn btn-ok';document.getElementById('next').className='steps';log('ok')}"
"function fail(){document.getElementById('next').className='steps';b.textContent='Ketik alamat di bawah';log('fail')}"
"b.addEventListener('click',function(){var t=document.createElement('textarea');t.value=U;t.setAttribute('readonly','');"
"t.style.position='fixed';t.style.top='0';t.style.opacity='0';document.body.appendChild(t);t.focus();t.select();t.setSelectionRange(0,U.length);"
"var ok=false;try{ok=document.execCommand('copy')}catch(x){}document.body.removeChild(t);"
"if(ok){done();return}if(navigator.clipboard&&navigator.clipboard.writeText){navigator.clipboard.writeText(U).then(done,fail)}else fail()});"
"log('shown');"
"</script></body></html>";

// ---------------------------------------------------------------------------
// 2) SOS form (HTTPS, in Safari/Chrome). Also used for "update" mode.
//    Keeps the original contract: POST /sendSOS with jumlah, latitude,
//    longitude, accuracy, location_source and (update) is_update=1.
// ---------------------------------------------------------------------------
static const char LENTERA_FORM_SCRIPT[] PROGMEM =
"<script>"
"var sending=false,gpsPending=null,S=document.getElementById('loc');"
"function st(t,c){S.textContent=t;S.className='chip '+c}"
"function setLoc(a,b,c,s){['latitude','longitude','accuracy'].forEach(function(k,i){document.getElementById(k).value=[a,b,c][i]});"
"document.getElementById('locationSource').value=s}"
"function once(o,w){return new Promise(function(d){var f=false,t=setTimeout(function(){if(!f){f=true;d(null)}},w);"
"try{navigator.geolocation.getCurrentPosition(function(p){if(!f){f=true;clearTimeout(t);d(p)}},function(){if(!f){f=true;clearTimeout(t);d(null)}},o)}"
"catch(e){if(!f){f=true;clearTimeout(t);d(null)}}})}"
"function locate(){if(gpsPending)return gpsPending;gpsPending=new Promise(async function(res){setLoc('','','','UNAVAILABLE');"
"if(!window.isSecureContext||!navigator.geolocation){st('Lokasi tidak tersedia','c-warn');gpsPending=null;res(false);return}"
"st('Mencari lokasi\\u2026','c-info');"
"var p=await once({enableHighAccuracy:true,timeout:12000,maximumAge:15000},14000);"
"if(!p)p=await once({enableHighAccuracy:false,timeout:8000,maximumAge:60000},10000);"
"if(!p){st('Lokasi belum ditemukan','c-warn');gpsPending=null;res(false);return}"
"setLoc(p.coords.latitude.toFixed(6),p.coords.longitude.toFixed(6),Number(p.coords.accuracy||0).toFixed(1),'PHONE_GPS');"
"st('Lokasi ditemukan \\u00b7 \\u00b1'+Math.round(p.coords.accuracy||0)+' m','c-ok');res(true)});return gpsPending}"
"function step(d){var i=document.getElementById('jumlah'),v=parseInt(i.value||'0',10)+d;i.value=v<1?1:v}"
"async function submitSOS(e){e.preventDefault();if(sending)return false;"
"var i=document.getElementById('jumlah');if(!(parseInt(i.value,10)>=1)){i.value=1}"
"sending=true;var b=document.getElementById('send'),label=b.textContent;b.disabled=true;b.textContent='Mengambil lokasi\\u2026';"
"var ok=await locate();"
"if(!ok&&!window.confirm('Lokasi GPS belum ditemukan. Kirim SOS tanpa lokasi?')){sending=false;b.disabled=false;b.textContent=label;return false}"
"b.textContent='Mengirim\\u2026';document.getElementById('sosForm').submit();return false}"
"window.addEventListener('load',locate);"
"</script>";

inline String getPortalPage(String reportId, bool updateMode) {
  (void)reportId;  // identity stays server-side; not shown to the victim
  String h;
  h.reserve(9000);
  h += LENTERA_HEAD("LENTERA SOS");
  h += "<section class='card'>";
  h += updateMode ? "<h1>Perbarui Jumlah Korban</h1><p class='sub'>Masukkan jumlah korban terbaru.</p>"
                  : "<h1>Butuh Bantuan?</h1><p class='sub'>Masukkan jumlah orang yang membutuhkan pertolongan.</p>";
  h += "<div class='loc'><span id='loc' class='chip c-info'>Mencari lokasi…</span></div>"
       "<form id='sosForm' action='/sendSOS' method='POST' onsubmit='return submitSOS(event)'>"
       "<input type='hidden' id='latitude' name='latitude'>"
       "<input type='hidden' id='longitude' name='longitude'>"
       "<input type='hidden' id='accuracy' name='accuracy'>"
       "<input type='hidden' id='locationSource' name='location_source' value='UNAVAILABLE'>";
  if (updateMode) h += "<input type='hidden' name='is_update' value='1'>";
  h += "<label for='jumlah'>Jumlah orang</label>"
       "<div class='stepper'><button type='button' onclick='step(-1)' aria-label='Kurangi'>−</button>"
       "<input id='jumlah' name='jumlah' type='number' inputmode='numeric' min='1' value='1' required>"
       "<button type='button' onclick='step(1)' aria-label='Tambah'>+</button></div>";
  h += updateMode ? "<button id='send' class='btn btn-sos' type='submit'>Perbarui laporan</button>"
                  : "<button id='send' class='btn btn-sos' type='submit'>Kirim SOS</button>";
  h += "</form></section><p class='foot' style='color:#C9D2E3'>Tetap terhubung ke Wi-Fi LENTERA-SOS.</p></main>";
  h += LENTERA_FORM_SCRIPT;
  h += "</body></html>";
  return h;
}

// ---------------------------------------------------------------------------
// 3) Result page: sending -> received / not confirmed. Polls the existing
//    /ackStatus?message_id&token endpoint (RECEIVED / TIMEOUT / UNKNOWN / WAITING).
// ---------------------------------------------------------------------------
static const char LENTERA_RESULT_SCRIPT[] PROGMEM =
"<script>"
"var c=document.getElementById('st'),busy=false,fin=false,U=c.dataset.u==='1';"
"function show(i,t,s,ok){document.getElementById('ic').innerHTML=i;document.getElementById('tt').textContent=t;"
"document.getElementById('ss').textContent=s;document.getElementById('retry').className=ok?'hide':'btn btn-sos';fin=true}"
"var IOK=" "\"" ICON_OK "\"" ",IW=" "\"" ICON_WARN "\"" ";"
"async function chk(){if(busy||fin)return;busy=true;try{"
"var r=await fetch('/ackStatus?message_id='+encodeURIComponent(c.dataset.m)+'&token='+encodeURIComponent(c.dataset.t)+'&_='+Date.now(),{cache:'no-store'});"
"var d=await r.json();"
"if(d.status==='RECEIVED')show(IOK,U?'Pembaruan berhasil dikirim':'SOS berhasil dikirim','Laporan Anda sudah diterima posko.',true);"
"else if(d.status==='TIMEOUT'||d.status==='UNKNOWN')show(IW,'Belum terkonfirmasi','Laporan mungkin belum sampai ke posko. Coba kirim ulang.',false)"
"}catch(e){document.getElementById('ss').textContent='Koneksi terputus. Sambungkan lagi ke Wi-Fi LENTERA-SOS.'}finally{busy=false}}"
"setInterval(chk,700);chk();"
"</script>";

inline String getResultPage(bool queued, String reportId, int victimCount, bool updateMode,
                            bool locationAvailable, String latitude, String longitude,
                            String accuracy, String ackToken) {
  (void)latitude; (void)longitude;
  String h;
  h.reserve(9000);
  h += LENTERA_HEAD("LENTERA SOS");
  h += "<section class='card'>";
  if (queued) {
    h += "<div id='ic'>" ICON_WAIT "</div>"
         "<h1 id='tt'>Mengirim ke posko…</h1>"
         "<p id='ss' class='sub'>Tunggu sebentar, laporan sedang dikirim lewat radio.</p>";
  } else {
    h += "<div id='ic'>" ICON_WARN "</div>"
         "<h1 id='tt'>Laporan belum terkirim</h1>"
         "<p id='ss' class='sub'>Laporan lain dari HP ini masih diproses. Tunggu sebentar, lalu coba lagi.</p>";
  }
  h += "<div class='rows'><div><span>Jumlah korban</span><b>" + String(victimCount) + " orang</b></div>";
  h += String("<div><span>Lokasi</span><b>") +
       (locationAvailable ? String("GPS · ±") + accuracy + " m" : String("Tanpa GPS")) + "</b></div></div>";
  h += "<a id='retry' class='" + String(queued ? "hide" : "btn btn-sos") + "' href='/' style='margin:0 0 10px'>Kirim ulang</a>";
  h += "<a class='btn btn-navy' href='/update'>Perbarui jumlah korban</a>";
  h += "</section><p class='foot' style='color:#C9D2E3'>Tetap terhubung ke Wi-Fi LENTERA-SOS sampai laporan diterima.</p></main>";
  if (queued) {
    h += "<i id='st' data-m='" + reportId + "' data-t='" + ackToken + "' data-u='" + String(updateMode ? "1" : "0") + "'></i>";
    h += LENTERA_RESULT_SCRIPT;
  }
  h += "</body></html>";
  return h;
}

// ---------------------------------------------------------------------------
// 4) Identity error (phone's IP could not be matched to its WiFi address yet).
// ---------------------------------------------------------------------------
static const char LENTERA_IDENTITY_ERROR_PAGE[] PROGMEM =
LENTERA_HEAD("LENTERA SOS")
"<section class='card'>" ICON_WARN
"<h1>HP belum dikenali</h1>"
"<p class='sub'>Sambungkan ulang ke Wi-Fi LENTERA-SOS, lalu coba lagi.</p>"
"<a class='btn btn-navy' href='/'>Coba lagi</a>"
"</section></main></body></html>";

inline String getIdentityErrorPage() { return String(LENTERA_IDENTITY_ERROR_PAGE); }

// 1) wrapper kept in the .ino: getHTTPEntryPage() returns LENTERA_PORTAL_PAGE.
