#include <ESP8266WiFi.h> 
#include <ESP8266WebServer.h> 
  
// ========== PIN CONFIGURATION ========== 
#define LED_PIN D5 
#define LDR_PIN D2 
#define BPW_PIN A0 
  
// ========== WIFI CONFIGURATION ========== 
const char* ssid = "LiFi_NodeMCU"; 
const char* password = "12345678"; 
  
ESP8266WebServer server(80); 
  
// ========== OOK CONFIGURATION ========== 
const int threshold = 20; 
const unsigned long BIT_TIME = 200; 
  
const byte dataSets[5][8] = { 
  {1,0,1,1,0,0,1,0}, 
  {1,1,0,0,1,0,1,0}, 
  {0,1,0,1,0,1,0,1}, 
  {1,1,1,1,0,0,0,0}, 
  {0,0,0,0,1,1,1,1} 
}; 
  
const int TOTAL_SETS = 5; 
  
int currentSet = 0; 
int displayedSequence = 1; 
  
String txData = ""; 
String rxData = ""; 
 
 
  
int bpwValue = 0; 
int ldrState = 0; 
  
unsigned long totalBits = 0; 
unsigned long totalErrors = 0; 
  
float frameBER = 0; 
float cumulativeBER = 0; 
  
// ========== DASHBOARD HTML ========== 
  
const char webpage[] PROGMEM = R"rawliteral( 
<!DOCTYPE html> 
<html> 
<head> 
<meta name="viewport" content="width=device-width, initial-scale=1"> 
<title>Li-Fi Monitoring System</title> 
  
<style> 
body { 
  font-family: Arial; 
  text-align: center; 
  background: #eef2f7; 
  margin: 12px; 
} 
h2 { color: #123b67; } 
.card { 
  background: white; 
  padding: 14px; 
  margin: 14px auto; 
  border-radius: 12px; 
  max-width: 600px; 
  box-shadow: 0 2px 8px #bbb; 
} 
canvas { 
  width: 100%; 
  height: 220px; 
} 
.value { 
  font-size: 21px; 
  font-weight: bold; 
  color: #087b50; 
  overflow-wrap: anywhere; 
} 
</style> 
</head> 
  
<body> 
 
 
  
<h2>Li-Fi Communication Monitor</h2> 
  
<div class="card"> 
<h3>Transmitted Data (TX)</h3> 
<div class="value" id="tx">---</div> 
<h3>Received Data (RX)</h3> 
<div class="value" id="rx">---</div> 
</div> 
  
<div class="card"> 
<h3>1. BPW34 Reading vs Time</h3> 
<canvas id="bpwGraph"></canvas> 
<div class="value" id="bpw">0</div> 
</div> 
  
<div class="card"> 
<h3>2. Frame BER vs Time</h3> 
<canvas id="berGraph"></canvas> 
<div class="value" id="ber">0%</div> 
<p>Cumulative BER: <span id="cumBER">0%</span></p> 
</div> 
  
<div class="card"> 
<h3>3. TX and RX Bit Comparison</h3> 
<canvas id="dataGraph"></canvas> 
</div> 
  
<div class="card"> 
<h3>4. Ambient Light Status vs Time</h3> 
<canvas id="ldrGraph"></canvas> 
<div class="value" id="ldr">---</div> 
</div> 
  
<div class="card"> 
<h3>Communication Statistics</h3> 
<p>Total bits: <span id="bits">0</span></p> 
<p>Total errors: <span id="errors">0</span></p> 
<p>Sequence: <span id="seq">0</span></p> 
</div> 
  
<script> 
  
const history = { 
  bpw: [], 
  ber: [], 
  ldr: [] 
}; 
  
 
 
function drawGraph(id, values, label, maxValue) { 
  
  const canvas = document.getElementById(id); 
  const ctx = canvas.getContext("2d"); 
  
  const ratio = window.devicePixelRatio || 1; 
  
  const w = canvas.clientWidth * ratio; 
  const h = 220 * ratio; 
  
  canvas.width = w; 
  canvas.height = h; 
  
  ctx.clearRect(0, 0, w, h); 
  
  const left = 45 * ratio; 
  const right = 10 * ratio; 
  const top = 15 * ratio; 
  const bottom = 30 * ratio; 
  
  const graphW = w - left - right; 
  const graphH = h - top - bottom; 
  
  ctx.strokeStyle = "#cccccc"; 
  ctx.fillStyle = "#333333"; 
  ctx.font = (11 * ratio) + "px Arial"; 
  
  for (let i = 0; i <= 4; i++) { 
  
    const y = top + graphH * i / 4; 
  
    ctx.beginPath(); 
    ctx.moveTo(left, y); 
    ctx.lineTo(w-right, y); 
    ctx.stroke(); 
  
    ctx.fillText( 
      (maxValue * (1-i/4)).toFixed(0), 
      3 * ratio, 
      y + 4 * ratio 
    ); 
  } 
  
  if (values.length > 1) { 
  
    ctx.strokeStyle = "#087b50"; 
    ctx.lineWidth = 2 * ratio; 
    ctx.beginPath(); 
  
 
 
    values.forEach((v, i) => { 
  
      const x = left + i/(values.length-1)*graphW; 
  
      const y = top + 
        (1-Math.max(0,Math.min(v,maxValue))/maxValue)*graphH; 
  
      if (i === 0) ctx.moveTo(x,y); 
      else ctx.lineTo(x,y); 
    }); 
  
    ctx.stroke(); 
  } 
  
  ctx.fillStyle = "#333333"; 
  ctx.fillText(label, left, h-5*ratio); 
} 
  
function drawDataGraph(tx, rx) { 
  
  const canvas = document.getElementById("dataGraph"); 
  const ctx = canvas.getContext("2d"); 
  
  const ratio = window.devicePixelRatio || 1; 
  const w = canvas.clientWidth * ratio; 
  const h = 220 * ratio; 
  
  canvas.width = w; 
  canvas.height = h; 
  
  ctx.clearRect(0,0,w,h); 
  
  const left = 40*ratio; 
  const graphW = w-left-10*ratio; 
  
  function plot(bits,color,center) { 
  
    if (!bits || bits.length !== 8) return; 
  
    ctx.strokeStyle = color; 
    ctx.lineWidth = 2*ratio; 
    ctx.beginPath(); 
  
    for(let i=0;i<8;i++) { 
  
      const x = left + i/7*graphW; 
      const y = center - Number(bits[i])*45*ratio; 
  
      if(i===0) ctx.moveTo(x,y); 
 
 
      else ctx.lineTo(x,y); 
    } 
  
    ctx.stroke(); 
  } 
  
  ctx.fillStyle="#087b50"; 
  ctx.fillText("TX",5*ratio,40*ratio); 
  
  ctx.fillStyle="#e07818"; 
  ctx.fillText("RX",5*ratio,125*ratio); 
  
  plot(tx,"#087b50",70*ratio); 
  plot(rx,"#e07818",155*ratio); 
} 
  
async function updateData() { 
  
  try { 
  
    const response = await fetch("/data"); 
    const d = await response.json(); 
  
    document.getElementById("tx").innerText = d.tx; 
    document.getElementById("rx").innerText = d.rx; 
  
    document.getElementById("bpw").innerText = d.bpw; 
    document.getElementById("ber").innerText = d.frameBER + "%"; 
    document.getElementById("cumBER").innerText = 
      d.cumBER + "%"; 
  
    document.getElementById("ldr").innerText = d.ldr; 
  
    document.getElementById("bits").innerText = d.bits; 
    document.getElementById("errors").innerText = d.errors; 
    document.getElementById("seq").innerText = d.seq; 
  
    history.bpw.push(Number(d.bpw)); 
    history.ber.push(Number(d.frameBER)); 
    history.ldr.push(d.ldr === "BRIGHT" ? 1 : 0); 
  
    ["bpw","ber","ldr"].forEach(k => { 
      if(history[k].length > 60) history[k].shift(); 
    }); 
  
    drawGraph( 
      "bpwGraph", 
      history.bpw, 
      "Recent samples", 
 
 
      1024 
    ); 
  
    drawGraph( 
      "berGraph", 
      history.ber, 
      "Recent frames", 
      100 
    ); 
  
    drawGraph( 
      "ldrGraph", 
      history.ldr, 
      "DARK = 0, BRIGHT = 1", 
      1 
    ); 
  
    drawDataGraph(d.tx,d.rx); 
  
  } catch(error) { 
    console.log("Dashboard error:",error); 
  } 
} 
  
setInterval(updateData,500); 
updateData(); 
  
</script> 
</body> 
</html> 
)rawliteral"; 
  
// ========== WEB SERVER ========== 
  
void serviceWeb() { 
  server.handleClient(); 
  delay(1); 
} 
  
void waitWithWeb(unsigned long duration) { 
  
  unsigned long startTime = millis(); 
  
  while(millis()-startTime < duration) { 
    serviceWeb(); 
  } 
} 
  
// ========== OOK TRANSMITTER AND RECEIVER ========== 
 
 
  
void transmitFrame() { 
  
  txData = ""; 
  rxData = ""; 
  
  displayedSequence = currentSet+1; 
  
  int frameErrors = 0; 
  
  for(int i=0;i<8;i++) { 
  
    byte bitValue = dataSets[currentSet][i]; 
  
    // Transmit using LED ON/OFF 
    digitalWrite( 
      LED_PIN, 
      bitValue ? HIGH : LOW 
    ); 
  
    txData += String(bitValue); 
  
    // Sample in the middle of bit period 
    waitWithWeb(BIT_TIME/2); 
  
    bpwValue = analogRead(BPW_PIN); 
  
    byte receivedBit = 
      (bpwValue > threshold) ? 1 : 0; 
  
    rxData += String(receivedBit); 
  
    if(bitValue != receivedBit) { 
      frameErrors++; 
    } 
  
    waitWithWeb(BIT_TIME/2); 
  } 
  
  digitalWrite(LED_PIN,LOW); 
  
  // Frame-by-frame BER 
  frameBER = (frameErrors / 8.0) * 100.0; 
  
  // Cumulative statistics 
  totalErrors += frameErrors; 
  totalBits += 8; 
  
  cumulativeBER = 
 
 
    (float)totalErrors / totalBits * 100.0; 
  
  // Select next frame 
  currentSet++; 
  
  if(currentSet >= TOTAL_SETS) { 
    currentSet = 0; 
  } 
} 
  
// ========== JSON DATA ========== 
  
void sendData() { 
  
  ldrState = digitalRead(LDR_PIN); 
  
  String ldrText = 
    ldrState ? "BRIGHT" : "DARK"; 
  
  String json = "{"; 
  
  json += "\"tx\":\"" + txData + "\","; 
  json += "\"rx\":\"" + rxData + "\","; 
  json += "\"bpw\":" + String(bpwValue) + ","; 
  json += "\"ldr\":\"" + ldrText + "\","; 
  json += "\"seq\":" + String(displayedSequence) + ","; 
  json += "\"bits\":" + String(totalBits) + ","; 
  json += "\"errors\":" + String(totalErrors) + ","; 
  json += "\"frameBER\":" + String(frameBER,2) + ","; 
  json += "\"cumBER\":" + String(cumulativeBER,2); 
  
  json += "}"; 
  
  server.send(200,"application/json",json); 
} 
  
// ========== SETUP ========== 
  
void setup() { 
  
  Serial.begin(115200); 
  
  pinMode(LED_PIN,OUTPUT); 
  pinMode(LDR_PIN,INPUT); 
  
  digitalWrite(LED_PIN,LOW); 
  
  WiFi.mode(WIFI_AP); 
  WiFi.softAP(ssid,password); 
 
 
  
  Serial.println(); 
  Serial.println("Li-Fi System Started"); 
  Serial.print("IP Address: "); 
  Serial.println(WiFi.softAPIP()); 
  
  server.on("/",[]() { 
    server.send_P(200,"text/html",webpage); 
  }); 
  
  server.on("/data",sendData); 
  
  server.begin(); 
} 
  
// ========== MAIN LOOP ========== 
  
void loop() { 
  
  serviceWeb(); 
  
  transmitFrame(); 
  
  waitWithWeb(500); 
}
