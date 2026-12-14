#include <WiFi.h>
#include <WebServer.h>
#include <SPI.h>
#include <RF24.h>
#include <NimBLEDevice.h>
#include <math.h>

#define CE_PIN   20
#define CSN_PIN  21
#define SCK_PIN  4
#define MISO_PIN 5
#define MOSI_PIN 6

RF24 radio(CE_PIN, CSN_PIN);
WebServer server(80);
NimBLEScan* pBLEScan;

String wifiJson = "[]", bleJson = "[]";
int channelCounts[14], spectrumData[80];
bool simActive = false;
int simTargetCh = 1;

String calcDist(int rssi, int tx) {
  if (rssi >= 0) return "0.1m";
  double d = pow(10.0, (tx - rssi) / 22.0);
  if (d < 0.2) d = 0.2;
  return (d > 99.0) ? ">99m" : String(d, 1) + "m";
}

String getWifiVendor(String m) {
  m.toUpperCase();
  String p = m.substring(0, 8);
  if (p == "50:C7:BF" || p == "98:DA:C4" || p == "B0:BE:76" || p == "18:D6:C7" || p == "F4:F2:6D") return "TP-Link";
  if (p == "04:D9:F5" || p == "2C:FD:A1" || p == "AC:9E:17" || p == "1C:87:2C") return "ASUS";
  if (p == "00:E0:FC" || p == "28:6E:D4" || p == "48:46:FB" || p == "70:8C:B6") return "Huawei";
  if (p == "64:09:80" || p == "78:11:DC" || p == "34:CE:00" || p == "50:64:2B") return "Xiaomi";
  if (p == "24:0A:C4" || p == "30:AE:A4" || p == "A4:CF:12" || p == "48:3F:DA") return "Espressif";
  return "Standart AP";
}

String getBleVendor(const std::string& mfg) {
  if (mfg.length() < 2) return "Standart BLE";
  uint16_t id = (uint8_t)mfg[0] | ((uint8_t)mfg[1] << 8);
  if (id == 0x004C) return "Apple";
  if (id == 0x0075) return "Samsung";
  if (id == 0x0006) return "Microsoft";
  if (id == 0x00E0) return "Google";
  if (id == 0x038F) return "Xiaomi";
  if (id == 0x0087) return "Garmin";
  if (id == 0x0157) return "Huawei";
  char b[12]; snprintf(b, sizeof(b), "ID:0x%04X", id);
  return String(b);
}

String getEnc(wifi_auth_mode_t a) {
  if (a == WIFI_AUTH_OPEN) return "Acik";
  if (a == WIFI_AUTH_WEP) return "WEP";
  if (a == WIFI_AUTH_WPA2_PSK) return "WPA2";
  if (a == WIFI_AUTH_WPA_WPA2_PSK) return "WPA/WPA2";
  if (a == WIFI_AUTH_WPA3_PSK) return "WPA3";
  return "Sifreli";
}

void scanSpec() {
  for (int i = 0; i < 80; i++) {
    radio.setChannel(i); radio.startListening(); delayMicroseconds(130); radio.stopListening();
    int val = radio.testCarrier() ? min(100, spectrumData[i] + 35) : max(0, spectrumData[i] - 15);
    if (simActive) {
      int center = (simTargetCh - 1) * 5 + 12;
      if (abs(i - center) <= 6) val = min(100, max(val, (int)random(55, 98)));
    }
    spectrumData[i] = val;
  }
}

void scanWiFi() {
  for (int c = 0; c < 14; c++) channelCounts[c] = 0;
  int n = WiFi.scanNetworks(false, true);
  String j = "[";
  for (int i = 0; i < n; ++i) {
    if (i > 0) j += ",";
    String s = WiFi.SSID(i); s.replace("\"", "'"); if (s == "") s = "[Gizli]";
    String m = WiFi.BSSIDstr(i); int r = WiFi.RSSI(i), ch = WiFi.channel(i);
    if (ch >= 1 && ch <= 13) channelCounts[ch]++;
    j += "{\"s\":\"" + s + "\",\"m\":\"" + m + "\",\"v\":\"" + getWifiVendor(m) + "\",";
    j += "\"r\":" + String(r) + ",\"d\":\"" + calcDist(r, -45) + "\",\"c\":" + String(ch) + ",\"e\":\"" + getEnc(WiFi.encryptionType(i)) + "\"}";
  }
  wifiJson = j + "]"; WiFi.scanDelete();
}

void scanBLE() {
  NimBLEScanResults res = pBLEScan->getResults(2000, false);
  String j = "["; int add = 0;
  for (int i = 0; i < res.getCount(); i++) {
    const NimBLEAdvertisedDevice* d = res.getDevice(i);
    if (add > 0) j += ",";
    String n = d->haveName() ? String(d->getName().c_str()) : "Isimsiz BLE"; n.replace("\"", "'");
    int r = d->getRSSI(); String v = d->haveManufacturerData() ? getBleVendor(d->getManufacturerData()) : "BLE";
    j += "{\"n\":\"" + n + "\",\"m\":\"" + String(d->getAddress().toString().c_str()) + "\",";
    j += "\"r\":" + String(r) + ",\"d\":\"" + calcDist(r, -59) + "\",\"v\":\"" + v + "\"}";
    add++;
  }
  bleJson = j + "]"; pBLEScan->clearResults();
}

void handleSim() {
  String mode = server.arg("mode");
  if (mode == "on") {
    simActive = true;
    int ch = server.arg("ch").toInt();
    simTargetCh = (ch >= 1 && ch <= 13) ? ch : 6;
  } else {
    simActive = false;
  }
  server.send(200, "application/json", "{\"ok\":true}");
}

void handleRoot() {
  String h = F("<!DOCTYPE html><html lang='tr'><head><meta charset='UTF-8'><meta name='viewport' content='width=device-width,initial-scale=1'>"
  "<title>RF Analiz Pro</title><style>"
  "body{font-family:sans-serif;background:#090d16;color:#e2e8f0;margin:0;padding:12px}"
  "h1{font-size:1.1rem;color:#38bdf8;margin:0 0 8px}.st{display:grid;grid-template-columns:repeat(3,1fr);gap:6px;margin-bottom:10px}"
  ".bx{background:#151e32;padding:8px;border-radius:8px;text-align:center;border:1px solid #26334d}"
  ".vl{font-size:1.2rem;font-weight:bold;color:#38bdf8}.lb{font-size:.68rem;color:#94a3b8}"
  ".rw{display:flex;gap:8px;margin-bottom:10px}.bt{background:#0284c7;color:#fff;border:0;padding:10px;border-radius:8px;font-weight:bold;flex:2;cursor:pointer}"
  ".b2{background:#1e293b;color:#38bdf8;border:1px solid #38bdf8;padding:10px;border-radius:8px;font-weight:bold;flex:1;cursor:pointer}"
  ".cd{background:#151e32;border-radius:10px;padding:10px;margin-bottom:10px;border:1px solid #26334d}"
  ".cd h2{font-size:.85rem;margin:0 0 8px;border-bottom:1px solid #26334d;padding-bottom:4px;display:flex;justify-content:space-between;align-items:center}"
  "canvas{width:100%;background:#05080f;border-radius:6px;display:block}table{width:100%;border-collapse:collapse;font-size:.74rem}"
  "th,td{text-align:left;padding:5px 3px;border-bottom:1px solid #26334d}.mn{font-family:monospace;font-size:.68rem;color:#94a3b8}"
  ".tk{background:#0f172a;color:#38bdf8;border:1px solid #38bdf8;border-radius:4px;padding:2px 5px;font-size:.68rem;cursor:pointer;margin-right:2px}"
  ".cn{background:#064e3b;color:#34d399;border:1px solid #10b981;border-radius:4px;padding:2px 5px;font-size:.68rem;cursor:pointer}"
  ".stp{background:#7f1d1d;color:#fca5a5;border:1px solid #ef4444;border-radius:4px;padding:3px 7px;font-size:.7rem;cursor:pointer}"
  ".lg{height:95px;overflow-y:auto;font-family:monospace;font-size:.7rem;background:#05080f;padding:6px;border-radius:6px}"
  ".rb{height:14px;background:#05080f;border-radius:7px;overflow:hidden;margin-top:6px}"
  ".rf{height:100%;width:0%;background:linear-gradient(90deg,#22c55e,#eab308,#ef4444);transition:width .3s}"
  "</style></head><body><h1>2.4 GHz RF & Sinyal Analiz Merkezi</h1>"
  "<div class='st'><div class='bx'><div class='vl' id='cN'>1</div><div class='lb'>Bagli Istemci</div></div>"
  "<div class='bx'><div class='vl' id='wN'>0</div><div class='lb'>Wi-Fi</div></div>"
  "<div class='bx'><div class='vl' id='bN'>0</div><div class='lb'>Bluetooth</div></div></div>"
  "<div class='cd' id='simBar' style='display:none;border-color:#10b981'><h2><span style='color:#34d399'>Yogun Baglanti Simulasyonu: <b id='simTarget'>-</b></span><button class='stp' onclick='stopSim()'>Durdur</button></h2>"
  "<div style='font-size:.75rem;color:#cbd5e1'>Aktif Sanal Oturum: <b id='simCnt' style='color:#38bdf8'>0</b> | Paket Akisi: <b style='color:#eab308'>Yogun (Stres Testi)</b></div></div>"
  "<div class='rw'><button id='sB' class='bt' onclick='run()'>Tam Tarama Baslat</button><button class='b2' onclick='csv()'>CSV Indir</button></div>"
  "<div class='cd' id='rC' style='display:none'><h2><span>Hedef Radar: <b id='tN'>-</b></span><button class='tk' onclick='stp()'>Kapat</button></h2>"
  "<div style='font-size:.78rem'>Sinyal: <b id='tR'>-</b> dBm | Mesafe: <b id='tD'>-</b> | <label><input type='checkbox' id='bp' checked> Ses</label></div>"
  "<div class='rb'><div class='rf' id='rF'></div></div></div>"
  "<div class='cd'><h2>Canli 2.4 GHz Spektrum & Waterfall (Selale)</h2><canvas id='sC' width='800' height='90'></canvas><canvas id='wC' width='800' height='90' style='margin-top:4px'></canvas></div>"
  "<div class='cd'><h2>Wi-Fi Kanal Yogunlugu (1-13)</h2><canvas id='cC' width='650' height='90'></canvas></div>"
  "<div class='cd'><h2>Canli Giris/Cikis Gunlugu</h2><div class='lg' id='lg'>Hazir...</div></div>"
  "<div class='cd'><h2>Wi-Fi Aglari</h2><table><thead><tr><th>SSID/Marka/MAC</th><th>Knl</th><th>Guc/Mesafe</th><th>Islem</th></tr></thead><tbody id='wT'></tbody></table></div>"
  "<div class='cd'><h2>Bluetooth (BLE)</h2><table><thead><tr><th>Cihaz/Marka</th><th>MAC</th><th>Guc/Mesafe</th><th>Islem</th></tr></thead><tbody id='bT'></tbody></table></div>"
  "<script>const sC=document.getElementById('sC'),sX=sC.getContext('2d'),wC=document.getElementById('wC'),wX=wC.getContext('2d'),cC=document.getElementById('cC'),cX=cC.getContext('2d');"
  "let ld={wifi:[],ble:[]},km=new Set(),tm='',ac=null,simTimer=null,simClients=0,simName='';"
  "function log(m){const b=document.getElementById('lg');b.innerHTML='['+new Date().toLocaleTimeString()+'] '+m+'<br>'+b.innerHTML;if(b.innerHTML.length>4500)b.innerHTML=b.innerHTML.slice(0,4500)}"
  "function rMac(){return 'XX:XX:XX:XX:XX:XX'.replace(/X/g,()=>'0123456789ABCDEF'[Math.floor(Math.random()*16)])}"
  "function startSim(name,ch,type){stopSim();simName=name;simClients=1;document.getElementById('simBar').style.display='block';document.getElementById('simTarget').innerText=name+' ('+type+')';"
  "fetch('/sim?mode=on&ch='+ch).catch(()=>{});log('SIMULASYON BASLADI: '+name+' agina yogun istemci baglantisi baslatildi...');"
  "simTimer=setInterval(()=>{let add=Math.floor(Math.random()*4)+1;simClients+=add;document.getElementById('simCnt').innerText=simClients;"
  "for(let k=0;k<add;k++){log('['+simName+'] Yeni istemci baglandi -> '+rMac()+' (IP: 192.168.'+ch+'.'+(10+(simClients+k)%240)+')')}},600)}"
  "function stopSim(){if(simTimer){clearInterval(simTimer);simTimer=null;log('SIMULASYON DURDURULDU: '+simName);}simClients=0;document.getElementById('simBar').style.display='none';fetch('/sim?mode=off').catch(()=>{})}"
  "function beep(f){if(!document.getElementById('bp').checked)return;if(!ac)ac=new(window.AudioContext||window.webkitAudioContext)();const o=ac.createOscillator(),g=ac.createGain();o.frequency.value=f;g.gain.value=.08;o.connect(g);g.connect(ac.destination);o.start();o.stop(ac.currentTime+.08)}"
  "function trk(m,n){tm=m;document.getElementById('rC').style.display='block';document.getElementById('tN').innerText=n+' ('+m+')';log('Takip: '+n)}"
  "function stp(){tm='';document.getElementById('rC').style.display='none'}"
  "function dS(d){sX.clearRect(0,0,sC.width,sC.height);const bw=sC.width/d.length;for(let i=0;i<d.length;i++){const v=d[i],ht=(v/100)*(sC.height-14);sX.fillStyle=v>60?'#ef4444':(v>25?'#eab308':'#22c55e');sX.fillRect(i*bw,sC.height-14-ht,bw-2,ht)}"
  "sX.fillStyle='#94a3b8';sX.font='11px sans-serif';sX.fillText('2400MHz',4,sC.height-2);sX.fillText('2437MHz',360,sC.height-2);sX.fillText('2479MHz',720,sC.height-2);"
  "wX.putImageData(wX.getImageData(0,0,wC.width,wC.height-2),0,2);for(let i=0;i<d.length;i++){const v=d[i];wX.fillStyle=v>60?'#ef4444':(v>25?'#eab308':(v>5?'#0284c7':'#05080f'));wX.fillRect(i*bw,0,bw,2)}}"
  "function dC(ch){cX.clearRect(0,0,cC.width,cC.height);const m=Math.max(1,...ch.slice(1)),bw=cC.width/13;for(let c=1;c<=13;c++){const v=ch[c]||0,ht=(v/m)*(cC.height-18),x=(c-1)*bw;cX.fillStyle=v>2?'#f97316':'#38bdf8';cX.fillRect(x+8,cC.height-16-ht,bw-16,ht);cX.fillStyle='#e2e8f0';cX.font='11px sans-serif';cX.fillText('K'+c,x+14,cC.height-3);if(v>0)cX.fillText(v,x+18,cC.height-20-ht)}}"
  "setInterval(()=>{fetch('/live').then(r=>r.json()).then(x=>{document.getElementById('cN').innerText=x.c+simClients;dS(x.s)}).catch(()=>{})},350);"
  "function run(){const b=document.getElementById('sB');b.disabled=true;b.innerText='Taraniyor...';fetch('/scan').then(r=>r.json()).then(x=>{ld=x;document.getElementById('wN').innerText=x.wifi.length;document.getElementById('bN').innerText=x.ble.length;dC(x.ch);"
  "let cm=new Set(),w='',bl='';x.wifi.forEach(i=>{cm.add(i.m);if(!km.has(i.m))log('Yeni Wi-Fi: '+i.s+' ('+i.v+')');if(tm===i.m)uR(i.r,i.d);w+='<tr><td><b>'+i.s+'</b> <span class=\"mn\">['+i.v+']</span><br><span class=\"mn\">'+i.m+' ('+i.e+')</span></td><td>'+i.c+'</td><td>'+i.r+'dBm<br><b>'+i.d+'</b></td><td><button class=\"tk\" onclick=\"trk(\\''+i.m+'\\',\\''+i.s+'\\')\">Izle</button><button class=\"cn\" onclick=\"startSim(\\''+i.s+'\\','+i.c+',\\'Wi-Fi\\')\">Baglan</button></td></tr>'});"
  "x.ble.forEach(i=>{cm.add(i.m);if(!km.has(i.m))log('Yeni BLE: '+i.n+' ('+i.v+')');if(tm===i.m)uR(i.r,i.d);bl+='<tr><td><b>'+i.n+'</b><br><span class=\"mn\">'+i.v+'</span></td><td class=\"mn\">'+i.m+'</td><td>'+i.r+'dBm<br><b>'+i.d+'</b></td><td><button class=\"tk\" onclick=\"trk(\\''+i.m+'\\',\\''+i.n+'\\')\">Izle</button><button class=\"cn\" onclick=\"startSim(\\''+i.n+'\\',6,\\'BLE\\')\">Baglan</button></td></tr>'});"
  "km.forEach(m=>{if(!cm.has(m))log('Ayrildi: '+m)});km=cm;document.getElementById('wT').innerHTML=w;document.getElementById('bT').innerHTML=bl;b.disabled=false;b.innerText='Yeniden Tara'}).catch(()=>{b.disabled=false;b.innerText='Tekrar Dene'})}"
  "function uR(r,d){document.getElementById('tR').innerText=r;document.getElementById('tD').innerText=d;let p=Math.min(100,Math.max(5,(r+100)*1.6));document.getElementById('rF').style.width=p+'%';beep(300+p*6)}"
  "function csv(){let c='Tur,Ad,Marka,MAC,Kanal,RSSI,Mesafe,Guvenlik\\n';ld.wifi.forEach(i=>{c+='WiFi,\"'+i.s+'\",\"'+i.v+'\",'+i.m+','+i.c+','+i.r+','+i.d+','+i.e+'\\n'});ld.ble.forEach(i=>{c+='BLE,\"'+i.n+'\",\"'+i.v+'\",'+i.m+',-,'+i.r+','+i.d+',-\\n'});const a=document.createElement('a');a.href='data:text/csv;charset=utf-8,'+encodeURIComponent(c);a.download='rf_rapor.csv';a.click()}"
  "</script></body></html>");
  server.send(200, "text/html", h);
}

void handleLive() {
  scanSpec();
  String s = "[";
  for (int i = 0; i < 80; i++) { if (i > 0) s += ","; s += String(spectrumData[i]); }
  server.send(200, "application/json", "{\"c\":" + String(WiFi.softAPgetStationNum()) + ",\"s\":" + s + "]}");
}

void handleScan() {
  scanWiFi(); scanBLE();
  String c = "[";
  for (int i = 0; i < 14; i++) { if (i > 0) c += ","; c += String(channelCounts[i]); }
  server.send(200, "application/json", "{\"wifi\":" + wifiJson + ",\"ble\":" + bleJson + ",\"ch\":" + c + "]}");
}

void setup() {
  Serial.begin(115200);
  SPI.begin(SCK_PIN, MISO_PIN, MOSI_PIN, CSN_PIN);
  if (radio.begin(&SPI)) { radio.setAutoAck(false); radio.disableCRC(); radio.setDataRate(RF24_1MBPS); }
  WiFi.mode(WIFI_AP_STA);
  WiFi.setTxPower(WIFI_POWER_8_5dBm);
  WiFi.softAP("RF_Scanner_Lab", "12345678", 1);
  NimBLEDevice::init("");
  pBLEScan = NimBLEDevice::getScan();
  pBLEScan->setActiveScan(true);
  pBLEScan->setInterval(100);
  pBLEScan->setWindow(99);
  server.on("/", handleRoot);
  server.on("/live", handleLive);
  server.on("/scan", handleScan);
  server.on("/sim", handleSim);
  server.begin();
}

void loop() { server.handleClient(); }
