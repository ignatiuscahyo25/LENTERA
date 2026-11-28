// LENTERA phone pages, built on the Lentera SOS design system
// (lentera-design-system/lentera-design): light mode only, tokens.css +
// components.css `lt-` classes, parang MotifStrip, one secang SOS button per
// screen, Bahasa Indonesia copy (formal "Anda", uppercase verb-first buttons).
// The CSS is generated into lentera_design_css.h and stored once in flash.
// Every page is a single self-contained response (offline, 2-socket HTTPS server).
#pragma once
#include "lentera_design_css.h"

// ---------------------------------------------------------------------------
// Shared pieces
// ---------------------------------------------------------------------------
inline String lenteraHead(bool connectedBadge = true) {
  String h;
  h.reserve(12000);
  h += "<!DOCTYPE html><html lang='id'><head><meta charset='utf-8'>"
       "<meta name='viewport' content='width=device-width,initial-scale=1'>"
       "<meta name='color-scheme' content='light'><link rel='icon' href='data:,'>"
       "<title>LENTERA SOS</title><style>";
  h += LENTERA_DESIGN_CSS;
  h += "</style></head><body><main class='lt-page lt-stack'>";
  // Brand header on the navy page: design-system lantern mark (wick = "!").
  h += "<header class='lt-brand'><svg viewBox='0 0 64 64' aria-hidden='true'>"
       "<circle cx='32' cy='7.5' r='4' style='fill:none;stroke:var(--secang)' stroke-width='3'/>"
       "<path d='M19 13h26l-4 7H23z' style='fill:var(--secang)'/>"
       "<rect x='15' y='20' width='34' height='32' rx='7' style='fill:var(--secang)'/>"
       "<rect x='20' y='52' width='24' height='6' rx='2' style='fill:var(--secang)'/>"
       "<rect x='29' y='25' width='6' height='16' rx='3' style='fill:var(--on-secang)'/>"
       "<circle cx='32' cy='46.5' r='3.2' style='fill:var(--on-secang)'/></svg>LENTERA SOS</header>";
  if (connectedBadge) h += "<span id='badge' class='lt-badge'>Terhubung ke jaringan bantuan</span>";
  return h;
}

#define LT_MOTIF "<div class='lt-motif lt-motif-parang' aria-hidden='true'></div>"
#define LT_ICON_CHECK "<svg viewBox='0 0 24 24' fill='none' stroke='currentColor' stroke-width='3' " \
  "stroke-linecap='round' stroke-linejoin='round' aria-hidden='true'><path d='M5 12.5l4.5 4.5L19 7.5'/></svg>"
#define LT_ICON_CLOCK "<svg viewBox='0 0 24 24' fill='none' stroke='currentColor' stroke-width='2.5' " \
  "stroke-linecap='round' aria-hidden='true'><circle cx='12' cy='12' r='9'/><path d='M12 7v5l3 2'/></svg>"

// ---------------------------------------------------------------------------
// 1) Captive portal (inside the WiFi popup). The popup cannot open Safari or
//    use GPS (verified on iOS 18.7), so: copy the address, open a browser.
// ---------------------------------------------------------------------------
static const char LT_PORTAL_BODY[] PROGMEM = R"HTML(
<section class='lt-card'>)HTML" LT_MOTIF R"HTML(
<div class='lt-stack'><h1 class='lt-title'>Butuh pertolongan?</h1>
<p class='lt-body'>Tekan <b>SALIN ALAMAT</b>, lalu buka alamat ini di Safari atau Chrome.</p></div>
<div class='lt-data'><dl><div><dt>Alamat</dt><dd>lentera-sos.com</dd></div></dl></div>
<button id='copy' class='lt-btn lt-btn-secondary' type='button'>SALIN ALAMAT</button>
<div id='next' class='lt-notice lt-hide' role='status'><strong>Penting</strong>Tutup jendela ini dan pilih Gunakan tanpa Internet. Lalu buka Safari atau Chrome dan tempel alamat.</div>
</section></main>
<script>
var U='https://lentera-sos.com/',b=document.getElementById('copy'),n=document.getElementById('next');
function log(e){try{new Image().src='/handoff-log?m=copy&e='+e+'&_='+Date.now()}catch(x){}}
function done(){b.textContent='✔ ALAMAT DISALIN';b.className='lt-btn lt-btn-done';b.disabled=true;n.className='lt-notice';log('ok')}
function fail(){n.className='lt-notice lt-notice-error';n.innerHTML='<strong>Gagal</strong>Salin otomatis tidak berhasil. Ketik lentera-sos.com di Safari atau Chrome.';log('fail')}
b.addEventListener('click',function(){var t=document.createElement('textarea');t.value=U;t.setAttribute('readonly','');
t.style.position='fixed';t.style.top='0';t.style.opacity='0';document.body.appendChild(t);t.focus();t.select();t.setSelectionRange(0,U.length);
var ok=false;try{ok=document.execCommand('copy')}catch(x){}document.body.removeChild(t);
if(ok){done();return}if(navigator.clipboard&&navigator.clipboard.writeText){navigator.clipboard.writeText(U).then(done,fail)}else fail()});
log('shown');
</script></body></html>)HTML";

inline String getLenteraPortalPage() {
  String h = lenteraHead();
  h += LT_PORTAL_BODY;
  return h;
}

// ---------------------------------------------------------------------------
// 2) SOS form (HTTPS, Safari/Chrome) - SosScreen order: badge, motif, title,
//    instruction, report data, stepper, one SOS button. Also "update" mode.
//    Contract unchanged: POST /sendSOS with jumlah, latitude, longitude,
//    accuracy, location_source and (update) is_update=1.
// ---------------------------------------------------------------------------
static const char LT_FORM_SCRIPT[] PROGMEM = R"JS(<script>
var sending=false,gpsPending=null,L=document.getElementById('loc');
function setLoc(a,b,c,s){document.getElementById('latitude').value=a;document.getElementById('longitude').value=b;
document.getElementById('accuracy').value=c;document.getElementById('locationSource').value=s}
function once(o,w){return new Promise(function(d){var f=false,t=setTimeout(function(){if(!f){f=true;d(null)}},w);
try{navigator.geolocation.getCurrentPosition(function(p){if(!f){f=true;clearTimeout(t);d(p)}},function(){if(!f){f=true;clearTimeout(t);d(null)}},o)}
catch(e){if(!f){f=true;clearTimeout(t);d(null)}}})}
var MISS='Lokasi belum ditemukan. Laporan tetap bisa dikirim.';
function locate(){if(gpsPending)return gpsPending;gpsPending=new Promise(async function(res){setLoc('','','','UNAVAILABLE');
if(!window.isSecureContext||!navigator.geolocation){L.textContent=MISS;gpsPending=null;res(false);return}
L.textContent='Mencari lokasi…';
var p=await once({enableHighAccuracy:true,timeout:12000,maximumAge:15000},14000);
if(!p)p=await once({enableHighAccuracy:false,timeout:8000,maximumAge:60000},10000);
if(!p){L.textContent=MISS;gpsPending=null;res(false);return}
var la=p.coords.latitude.toFixed(6),lo=p.coords.longitude.toFixed(6),ac=Number(p.coords.accuracy||0);
setLoc(la,lo,ac.toFixed(1),'PHONE_GPS');L.textContent=la+', '+lo+' ±'+Math.round(ac)+' m';res(true)});return gpsPending}
function step(d){var i=document.getElementById('jumlah'),v=(parseInt(i.value,10)||1)+d;i.value=v<1?1:v}
async function submitSOS(e){e.preventDefault();if(sending)return false;sending=true;
var i=document.getElementById('jumlah');if(!(parseInt(i.value,10)>=1))i.value=1;
var b=document.getElementById('send');b.disabled=true;b.className='lt-btn lt-btn-sos is-busy';b.textContent='MENGIRIM…';
await locate();document.getElementById('sosForm').submit();return false}
window.addEventListener('load',locate);
</script>)JS";

inline String getPortalPage(String reportId, bool updateMode) {
  String h = lenteraHead();
  h += "<section class='lt-card'>" LT_MOTIF "<div class='lt-stack'>";
  h += updateMode
    ? "<h1 class='lt-title'>Perbarui Jumlah Korban</h1>"
      "<p class='lt-body'>Pilih jumlah korban terbaru, lalu tekan <b>PERBARUI LAPORAN</b>.</p>"
    : "<h1 class='lt-title'>Butuh Bantuan?</h1>"
      "<p class='lt-body'>Pilih jumlah orang yang butuh pertolongan, lalu tekan <b>KIRIM SOS</b>.</p>";
  h += "</div><div class='lt-data'><dl><div><dt>ID Laporan</dt><dd>" + reportId + "</dd></div>"
       "<div><dt>Lokasi HP</dt><dd id='loc' aria-live='polite'>Mencari lokasi…</dd></div></dl></div>"
       "<form id='sosForm' class='lt-stack' action='/sendSOS' method='POST' onsubmit='return submitSOS(event)'>"
       "<input type='hidden' id='latitude' name='latitude'><input type='hidden' id='longitude' name='longitude'>"
       "<input type='hidden' id='accuracy' name='accuracy'>"
       "<input type='hidden' id='locationSource' name='location_source' value='UNAVAILABLE'>";
  if (updateMode) h += "<input type='hidden' name='is_update' value='1'>";
  h += "<label class='lt-label' for='jumlah'>Jumlah orang yang butuh bantuan</label>"
       "<div class='lt-stepper'><button type='button' onclick='step(-1)' aria-label='Kurangi'>−</button>"
       "<input id='jumlah' name='jumlah' type='number' inputmode='numeric' min='1' value='1' aria-label='Jumlah korban' required>"
       "<button type='button' onclick='step(1)' aria-label='Tambah'>+</button></div>";
  h += updateMode ? "<button id='send' class='lt-btn lt-btn-sos' type='submit'>PERBARUI LAPORAN</button>"
                  : "<button id='send' class='lt-btn lt-btn-sos' type='submit'>KIRIM SOS</button>";
  h += "</form></section></main>";
  h += LT_FORM_SCRIPT;
  h += "</body></html>";
  return h;
}

// ---------------------------------------------------------------------------
// 3) Result: MENUNGGU POSKO -> SOS BERHASIL DIKIRIM -> countdown (10 s, stoppable
//    with PERBARUI JUMLAH KORBAN) -> SESI LAPORAN SELESAI (disconnect so others
//    can join: gotong royong). Not confirmed -> GAGAL notice + KIRIM ULANG.
//    Polls the existing /ackStatus?message_id&token (RECEIVED/TIMEOUT/UNKNOWN).
// ---------------------------------------------------------------------------
static const char LT_RESULT_SCRIPT[] PROGMEM = R"JS(<script>
var D=document.getElementById('st').dataset,busy=false,fin=false,$=function(i){return document.getElementById(i)};
var CHECK=")JS" LT_ICON_CHECK R"JS(";
function badge(c,t){$('badge').className='lt-badge'+c;$('badge').textContent=t}
function received(){fin=true;badge('','Terhubung ke jaringan bantuan');$('ic').className='lt-result-icon';$('ic').innerHTML=CHECK;
$('tt').textContent=D.u==='1'?'PEMBARUAN BERHASIL DIKIRIM':'SOS BERHASIL DIKIRIM';$('ss').textContent='Laporan Anda sudah diterima posko.';
$('cd').className='lt-countdown';var n=10,t=setInterval(function(){n--;$('cn').textContent=n;if(n<=0){clearInterval(t);ended()}},1000)}
function ended(){$('cd').className='lt-hide';$('data').className='lt-hide';$('tt').textContent='SESI LAPORAN SELESAI';
$('ss').textContent='Putuskan Wi-Fi LENTERA-SOS dari pengaturan HP Anda agar korban lain bisa terhubung.';try{window.close()}catch(e){}}
function failed(){fin=true;badge(' lt-badge-pending','Menunggu posko');$('tt').textContent='BELUM DITERIMA POSKO';
$('ss').textContent='Laporan mungkin belum sampai ke posko.';$('err').className='lt-notice lt-notice-error';$('retry').className='lt-btn lt-btn-sos'}
async function chk(){if(busy||fin)return;busy=true;try{
var r=await fetch('/ackStatus?message_id='+encodeURIComponent(D.m)+'&token='+encodeURIComponent(D.t)+'&_='+Date.now(),{cache:'no-store'});
var d=await r.json();if(d.status==='RECEIVED')received();else if(d.status==='TIMEOUT'||d.status==='UNKNOWN')failed();
else badge(' lt-badge-pending','Menunggu posko')}catch(e){badge(' lt-badge-offline','Koneksi terputus')}finally{busy=false}}
setInterval(chk,700);chk();
</script>)JS";

inline String getResultPage(bool queued, String reportId, int victimCount, bool updateMode,
                            bool locationAvailable, String latitude, String longitude,
                            String accuracy, String ackToken) {
  String h = lenteraHead();
  h += "<section class='lt-card'>" LT_MOTIF "<div class='lt-result'>"
       "<div id='ic' class='lt-result-icon is-pending'>" LT_ICON_CLOCK "</div>";
  h += queued ? "<h1 id='tt' class='lt-display'>MENUNGGU POSKO</h1>"
                "<p id='ss' class='lt-body'>Laporan sedang dikirim lewat radio. Tunggu sebentar.</p>"
              : "<h1 id='tt' class='lt-display'>LAPORAN BELUM TERKIRIM</h1>"
                "<p id='ss' class='lt-body'>Laporan lain dari HP ini masih diproses.</p>";
  h += "</div><div id='data' class='lt-data'><dl><div><dt>ID Laporan</dt><dd>" + reportId + "</dd></div>"
       "<div><dt>Jumlah korban</dt><dd>" + String(victimCount) + " orang</dd></div><div><dt>Lokasi HP</dt><dd>";
  h += locationAvailable ? latitude + ", " + longitude + " ±" + accuracy + " m"
                         : String("Lokasi belum ditemukan");
  h += "</dd></div></dl></div>";
  h += String("<div id='err' class='") + (queued ? "lt-hide" : "lt-notice lt-notice-error") +
       "' role='alert'><strong>Gagal</strong>Tunggu sebentar, lalu tekan KIRIM ULANG.</div>";
  h += "<div id='cd' class='lt-hide' role='timer' aria-live='polite'>Halaman ditutup dalam <b id='cn'>10</b> detik</div>";
  h += String("<a id='retry' class='") + (queued ? "lt-hide" : "lt-btn lt-btn-sos") + "' href='/'>KIRIM ULANG</a>";
  h += "<a class='lt-btn lt-btn-secondary' href='/update'>PERBARUI JUMLAH KORBAN</a></section></main>";
  if (queued) {
    h += "<i id='st' data-m='" + reportId + "' data-t='" + ackToken + "' data-u='" +
         String(updateMode ? "1" : "0") + "' hidden></i>";
    h += LT_RESULT_SCRIPT;
  }
  h += "</body></html>";
  return h;
}

// ---------------------------------------------------------------------------
// 4) Identity error: the phone's IP could not be matched to its WiFi address.
// ---------------------------------------------------------------------------
inline String getIdentityErrorPage() {
  String h = lenteraHead();
  h += "<section class='lt-card'>" LT_MOTIF
       "<div class='lt-stack'><h1 class='lt-title'>HP belum dikenali</h1>"
       "<p class='lt-body'>Sambungkan ulang ke Wi-Fi LENTERA-SOS, lalu tekan <b>COBA LAGI</b>.</p></div>"
       "<div class='lt-notice lt-notice-error' role='alert'><strong>Gagal</strong>Laporan belum bisa dibuat untuk HP ini.</div>"
       "<a class='lt-btn lt-btn-secondary' href='/'>COBA LAGI</a></section></main></body></html>";
  return h;
}
