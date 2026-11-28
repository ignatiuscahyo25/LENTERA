// LENTERA phone pages, ported from the approved concept board
// "LENTERA SOS screen concepts" (https://claude.ai/artifact/AL64fUofNZMzSKt1aVQrPz):
// navy page, one flat white card, siren logo on the popup, red "!" warning badge
// elsewhere, label/value rows, one red SOS button per screen, navy secondary.
// Light mode only. Each page is one self-contained response (offline hotspot,
// 2-socket HTTPS server); the stylesheet is stored once in flash.
#pragma once
#include "lentera_screens_css.h"

// ---------------------------------------------------------------------------
// Icons (inline SVG, no emoji)
// ---------------------------------------------------------------------------
#define LT_SIREN_57 "<svg width='57' height='57' viewBox='0 0 64 64' aria-hidden='true'>" \
  "<g stroke='#D7263D' stroke-width='3.5' stroke-linecap='round' fill='none'><path d='M32 3v7'/><path d='M11 11l5 5'/>" \
  "<path d='M53 11l-5 5'/><path d='M3 31h7'/><path d='M61 31h-7'/></g>" \
  "<path d='M16 46V35a16 16 0 0 1 32 0v11z' fill='#D7263D'/>" \
  "<path d='M24 35a8 8 0 0 1 8-8' fill='none' stroke='#FFFFFF' stroke-width='3' stroke-linecap='round'/>" \
  "<rect x='10' y='46' width='44' height='9' rx='3' fill='#0A2144'/></svg>"
#define LT_BADGE(S) "<svg width='" S "' height='" S "' viewBox='0 0 52 52' aria-hidden='true'>" \
  "<rect width='52' height='52' rx='13' fill='#D7263D'/><rect x='23' y='11' width='6' height='20' rx='3' fill='#FFFFFF'/>" \
  "<circle cx='26' cy='39' r='3.6' fill='#FFFFFF'/></svg>"
#define LT_ICON_OK "<svg width='72' height='72' viewBox='0 0 72 72' aria-hidden='true'>" \
  "<circle cx='36' cy='36' r='32' fill='none' stroke='#22A55B' stroke-width='5'/>" \
  "<path d='M22 37l9 9 19-20' fill='none' stroke='#22A55B' stroke-width='5' stroke-linecap='round' stroke-linejoin='round'/></svg>"
#define LT_ICON_WARN "<svg width='72' height='72' viewBox='0 0 72 72' aria-hidden='true'>" \
  "<circle cx='36' cy='36' r='32' fill='none' stroke='#B45309' stroke-width='5'/>" \
  "<rect x='33' y='18' width='6' height='24' rx='3' fill='#B45309'/><circle cx='36' cy='51' r='3.6' fill='#B45309'/></svg>"
#define LT_ICON_WAIT "<svg width='72' height='72' viewBox='0 0 72 72' aria-hidden='true'>" \
  "<circle cx='36' cy='36' r='32' fill='none' stroke='#E6E9EF' stroke-width='5'/>" \
  "<path class='spin' d='M36 4a32 32 0 0 1 32 32' fill='none' stroke='#B45309' stroke-width='5' stroke-linecap='round'/></svg>"
#define LT_CHECK_18 "<svg width='18' height='18' viewBox='0 0 24 24' fill='none' stroke='currentColor' stroke-width='3' " \
  "stroke-linecap='round' stroke-linejoin='round' aria-hidden='true'><path d='M5 12.5l4.5 4.5L19 7.5'/></svg>"
#define LT_MINI_BRAND "<div class='mini'>" LT_BADGE("28") "LENTERA SOS</div>"

inline String lenteraHead() {
  String h;
  h.reserve(9000);
  h += "<!DOCTYPE html><html lang='id'><head><meta charset='utf-8'>"
       "<meta name='viewport' content='width=device-width,initial-scale=1'>"
       "<meta name='color-scheme' content='light'><link rel='icon' href='data:,'>"
       "<title>LENTERA SOS</title><style>";
  h += LENTERA_SCREENS_CSS;
  h += "</style></head><body>";
  return h;
}

// ---------------------------------------------------------------------------
// 1-2) Portal (inside the WiFi popup): copy the address, open it in a browser.
//      iOS 18.7: the popup cannot open Safari or use GPS, so this is the path.
// ---------------------------------------------------------------------------
static const char LT_PORTAL_BODY[] PROGMEM =
"<main class='pg'><section class='card'>"
"<div class='brand'>" LT_SIREN_57 "LENTERA SOS</div>"
"<div class='ok'>Terhubung ke jaringan bantuan</div>"
"<div class='t'><h1>Butuh pertolongan?</h1>"
"<p>Salin alamat di bawah, lalu buka di Safari atau Chrome untuk mengirim SOS.</p></div>"
"<button id='copy' class='btn' type='button'>SALIN ALAMAT</button>"
"<div class='addr'>lentera-sos.com</div>"
"<div id='next' class='note hide' role='status'><span class='k'>PENTING</span>"
"<span id='nx'>Tutup jendela ini, pilih <b>Gunakan tanpa Internet</b>, lalu tempel alamat di Safari atau Chrome.</span></div>"
"</section></main>"
"<script>"
"var U='https://lentera-sos.com/',b=document.getElementById('copy'),n=document.getElementById('next');"
"function log(e){try{new Image().src='/handoff-log?m=copy&e='+e+'&_='+Date.now()}catch(x){}}"
"function done(){b.innerHTML=\"" LT_CHECK_18 "ALAMAT DISALIN\";b.className='btn done';b.disabled=true;n.className='note';log('ok')}"
"function fail(){document.getElementById('nx').textContent='Salin otomatis gagal. Ketik lentera-sos.com di Safari atau Chrome.';n.className='note';log('fail')}"
"b.addEventListener('click',function(){var t=document.createElement('textarea');t.value=U;t.setAttribute('readonly','');"
"t.style.position='fixed';t.style.top='0';t.style.opacity='0';document.body.appendChild(t);t.focus();t.select();t.setSelectionRange(0,U.length);"
"var ok=false;try{ok=document.execCommand('copy')}catch(x){}document.body.removeChild(t);"
"if(ok){done();return}if(navigator.clipboard&&navigator.clipboard.writeText){navigator.clipboard.writeText(U).then(done,fail)}else fail()});"
"log('shown');"
"</script></body></html>";

inline String getLenteraPortalPage() {
  String h = lenteraHead();
  h += LT_PORTAL_BODY;
  return h;
}

// ---------------------------------------------------------------------------
// 3/7) SOS form and update form (HTTPS, Safari/Chrome) - concept 3a:
//      logo above the card, plain number input. Contract unchanged:
//      POST /sendSOS with jumlah, latitude, longitude, accuracy,
//      location_source and (update) is_update=1.
// ---------------------------------------------------------------------------
static const char LT_FORM_SCRIPT[] PROGMEM =
"<script>"
"var sending=false,gpsPending=null,L=document.getElementById('loc');"
"function setLoc(a,b,c,s){document.getElementById('latitude').value=a;document.getElementById('longitude').value=b;"
"document.getElementById('accuracy').value=c;document.getElementById('locationSource').value=s}"
"function once(o,w){return new Promise(function(d){var f=false,t=setTimeout(function(){if(!f){f=true;d(null)}},w);"
"try{navigator.geolocation.getCurrentPosition(function(p){if(!f){f=true;clearTimeout(t);d(p)}},function(){if(!f){f=true;clearTimeout(t);d(null)}},o)}"
"catch(e){if(!f){f=true;clearTimeout(t);d(null)}}})}"
"function locate(){if(gpsPending)return gpsPending;gpsPending=new Promise(async function(res){setLoc('','','','UNAVAILABLE');"
"if(!window.isSecureContext||!navigator.geolocation){L.textContent='Belum ditemukan';gpsPending=null;res(false);return}"
"L.textContent='Mencari lokasi\\u2026';"
"var p=await once({enableHighAccuracy:true,timeout:12000,maximumAge:15000},14000);"
"if(!p)p=await once({enableHighAccuracy:false,timeout:8000,maximumAge:60000},10000);"
"if(!p){L.textContent='Belum ditemukan';gpsPending=null;res(false);return}"
"var la=p.coords.latitude.toFixed(6),lo=p.coords.longitude.toFixed(6),ac=Number(p.coords.accuracy||0);"
"setLoc(la,lo,ac.toFixed(1),'PHONE_GPS');L.innerHTML=la+', '+lo+'<br>\\u00b1'+Math.round(ac)+' m';res(true)});return gpsPending}"
"async function submitSOS(e){e.preventDefault();if(sending)return false;sending=true;"
"var i=document.getElementById('jumlah');if(!(parseInt(i.value,10)>=1))i.value=1;"
"var b=document.getElementById('send');b.disabled=true;b.textContent='MENGIRIM\\u2026';"
"await locate();document.getElementById('sosForm').submit();return false}"
"window.addEventListener('load',locate);"
"</script>";

inline String getPortalPage(String reportId, bool updateMode) {
  String h = lenteraHead();
  h += "<main class='pg top'><header class='hd'>" LT_BADGE("52") "LENTERA</header><section class='card f'>"
       "<div class='st'><span>Status jaringan</span><b>Terhubung</b></div><div class='t'>";
  h += updateMode ? "<h1>Perbarui Jumlah Korban</h1><p>Masukkan jumlah korban terbaru.</p>"
                  : "<h1>Butuh Bantuan?</h1><p>Masukkan jumlah orang yang butuh pertolongan.</p>";
  h += "</div><div class='rows'><div class='row'><span>ID Laporan</span><b class='m'>" + reportId + "</b></div>"
       "<div class='row'><span>Lokasi HP</span><b id='loc' class='m' aria-live='polite'>Mencari lokasi…</b></div></div>"
       "<form id='sosForm' class='fld' action='/sendSOS' method='POST' onsubmit='return submitSOS(event)'>"
       "<input type='hidden' id='latitude' name='latitude'><input type='hidden' id='longitude' name='longitude'>"
       "<input type='hidden' id='accuracy' name='accuracy'>"
       "<input type='hidden' id='locationSource' name='location_source' value='UNAVAILABLE'>";
  if (updateMode) h += "<input type='hidden' name='is_update' value='1'>";
  h += updateMode ? "<label for='jumlah'>Jumlah korban</label>" : "<label for='jumlah'>Jumlah orang</label>";
  h += "<input id='jumlah' name='jumlah' type='number' inputmode='numeric' min='1' value='1' required>";
  h += updateMode ? "<button id='send' class='btn sos' type='submit' style='margin-top:10px'>PERBARUI LAPORAN</button>"
                  : "<button id='send' class='btn sos' type='submit' style='margin-top:10px'>KIRIM SOS</button>";
  h += "</form></section></main>";
  h += LT_FORM_SCRIPT;
  h += "</body></html>";
  return h;
}

// ---------------------------------------------------------------------------
// 4/5/6/8/9) Result: MENUNGGU POSKO -> SOS BERHASIL DIKIRIM (+10 s countdown,
//      PERBARUI JUMLAH KORBAN) -> SESI LAPORAN SELESAI; or BELUM DITERIMA POSKO
//      with KIRIM ULANG. Polls the existing /ackStatus?message_id&token.
// ---------------------------------------------------------------------------
static const char LT_RESULT_SCRIPT[] PROGMEM =
"<script>"
"var D=document.getElementById('st').dataset,busy=false,fin=false,$=function(i){return document.getElementById(i)};"
"var IOK=\"" LT_ICON_OK "\",IW=\"" LT_ICON_WARN "\";"
"function show(id,on){$(id).classList.toggle('hide',!on)}"
"function received(){fin=true;$('ic').innerHTML=IOK;"
"$('tt').textContent=D.u==='1'?'PEMBARUAN BERHASIL DIKIRIM':'SOS BERHASIL DIKIRIM';"
"$('ss').textContent=D.u==='1'?'Jumlah korban terbaru sudah diterima posko.':'Laporan Anda sudah diterima posko.';"
"show('upd',true);show('cd',true);var n=10,t=setInterval(function(){n--;$('cn').textContent=n;if(n<=0){clearInterval(t);ended()}},1000)}"
"function ended(){$('tt').textContent='SESI LAPORAN SELESAI';$('ss').textContent='Terima kasih. Laporan Anda sudah diterima posko.';"
"['rows','upd','cd'].forEach(function(i){show(i,false)});show('bye',true);try{window.close()}catch(e){}}"
"function failed(){fin=true;$('ic').innerHTML=IW;$('tt').textContent='BELUM DITERIMA POSKO';"
"$('ss').innerHTML='Laporan mungkin belum sampai ke posko. Tekan <b>KIRIM ULANG</b>.';show('retry',true);show('upd',true)}"
"async function chk(){if(busy||fin)return;busy=true;try{"
"var r=await fetch('/ackStatus?message_id='+encodeURIComponent(D.m)+'&token='+encodeURIComponent(D.t)+'&_='+Date.now(),{cache:'no-store'});"
"var d=await r.json();if(d.status==='RECEIVED')received();else if(d.status==='TIMEOUT'||d.status==='UNKNOWN')failed()"
"}catch(e){$('ss').textContent='Koneksi terputus. Sambungkan lagi ke Wi-Fi LENTERA-SOS.'}finally{busy=false}}"
"setInterval(chk,700);chk();"
"</script>";

inline String getResultPage(bool queued, String reportId, int victimCount, bool updateMode,
                            bool locationAvailable, String latitude, String longitude,
                            String accuracy, String ackToken) {
  String h = lenteraHead();
  h += "<main class='pg'><section class='card'>" LT_MINI_BRAND "<div class='res'>";
  h += queued ? "<div id='ic'>" LT_ICON_WAIT "</div><h1 id='tt' class='r'>MENUNGGU POSKO</h1>"
                "<p id='ss'>Laporan sedang dikirim lewat radio. Jangan tutup halaman ini.</p>"
              : "<div id='ic'>" LT_ICON_WARN "</div><h1 id='tt' class='r'>LAPORAN BELUM TERKIRIM</h1>"
                "<p id='ss'>Laporan lain dari HP ini masih diproses. Tunggu sebentar, lalu tekan <b>KIRIM ULANG</b>.</p>";
  h += "</div><div id='rows' class='rows'><div class='row'><span>Jumlah korban</span><b>" + String(victimCount) +
       " orang</b></div><div class='row'><span>ID Laporan</span><b class='m'>" + reportId + "</b></div>"
       "<div class='row'><span>Lokasi HP</span><b class='m'>";
  h += locationAvailable ? latitude + ", " + longitude + "<br>±" + accuracy + " m" : String("Belum ditemukan");
  h += "</b></div></div>";
  h += String("<a id='retry' class='btn sos") + (queued ? " hide" : "") + "' href='/'>KIRIM ULANG</a>";
  h += String("<a id='upd' class='btn") + (queued ? " hide" : "") + "' href='/update'>PERBARUI JUMLAH KORBAN</a>";
  h += "<p id='cd' class='cd hide' role='timer' aria-live='polite'>Halaman ini ditutup dalam <b id='cn'>10</b> detik</p>"
       "<div id='bye' class='sep hide'><h2>Bantu korban lain terhubung</h2>"
       "<p>Putuskan Wi-Fi LENTERA-SOS dari pengaturan HP Anda agar orang lain bisa mengirim SOS.</p></div>"
       "</section></main>";
  if (queued) {
    h += "<i id='st' data-m='" + reportId + "' data-t='" + ackToken + "' data-u='" +
         String(updateMode ? "1" : "0") + "' hidden></i>";
    h += LT_RESULT_SCRIPT;
  }
  h += "</body></html>";
  return h;
}

// ---------------------------------------------------------------------------
// Identity error: the phone's IP could not be matched to its WiFi address yet.
// ---------------------------------------------------------------------------
inline String getIdentityErrorPage() {
  String h = lenteraHead();
  h += "<main class='pg'><section class='card'>" LT_MINI_BRAND
       "<div class='res'>" LT_ICON_WARN "<h1 class='r'>HP BELUM DIKENALI</h1>"
       "<p>Sambungkan ulang ke Wi-Fi LENTERA-SOS, lalu tekan <b>COBA LAGI</b>.</p></div>"
       "<a class='btn' href='/'>COBA LAGI</a></section></main></body></html>";
  return h;
}
