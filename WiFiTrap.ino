#include <WiFi.h>
#include <DNSServer.h>
#include <WebServer.h>

const char *AP_SSID = "Free Hostel WiFi";
const char *AP_DOMAIN = "wifi-login.net";
const IPAddress AP_IP(192, 168, 4, 1);
const IPAddress AP_NETMASK(255, 255, 255, 0);
const byte DNS_PORT = 53;

DNSServer dnsServer;
WebServer webServer(80);

// Fixed dummy data (never collect real information)
const char* DUMMY_NAME     = "Test User";
const char* DUMMY_ADDRESS  = "123 Demo Street";
const char* DUMMY_EMAIL    = "test@example.com";
const char* DUMMY_PASSWORD = "12345678";
const char* DUMMY_PHONE    = "0770000000";

const char PAGE_LOGIN[] PROGMEM = R"=====(
<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1.0">
<title>Create Profile</title>
<style>
  :root {
    --bg-page: #ececec;
    --card-bg: #ffffff;
    --border: #e4e4e7;
    --text-primary: #1d1d1f;
    --text-secondary: #6e6e73;
    --accent: #d9574a;
    --accent-dark: #c0493d;
    --error: #d9342b;
    --success: #1dbf73;
    --shadow: 0 4px 18px rgba(0,0,0,0.06);
    --shadow-hover: 0 8px 26px rgba(0,0,0,0.1);
  }
  * { box-sizing: border-box; }
  body {
    margin: 0;
    font-family: -apple-system, BlinkMacSystemFont, "SF Pro Display", "Segoe UI", Roboto, Helvetica, Arial, sans-serif;
    background: var(--bg-page);
    color: var(--text-primary);
    display: flex;
    flex-direction: column;
    align-items: center;
    min-height: 100vh;
    padding: 50px 16px;
  }
  .card {
    width: 100%;
    max-width: 460px;
    background: var(--card-bg);
    border-radius: 24px;
    box-shadow: var(--shadow);
    padding: 44px 40px 40px;
    animation: fadeIn 0.6s ease;
  }
  @keyframes fadeIn {
    from { opacity: 0; transform: translateY(12px); }
    to { opacity: 1; transform: translateY(0); }
  }
  h1 {
    font-size: 26px;
    font-weight: 700;
    letter-spacing: -0.02em;
    margin: 0 0 30px;
  }
  .field { margin-bottom: 24px; }
  label {
    display: block;
    font-size: 15px;
    font-weight: 500;
    color: var(--text-primary);
    margin-bottom: 8px;
  }
  .input-wrap { position: relative; }
  input {
    width: 100%;
    padding: 13px 16px;
    font-size: 15px;
    font-family: inherit;
    color: var(--text-primary);
    background: var(--card-bg);
    border: 1px solid var(--border);
    border-radius: 10px;
    outline: none;
  }
  input[readonly] {
    background: #f8f8f8;
    color: #555;
  }
  .toggle-visibility {
    position: absolute;
    right: 12px;
    top: 50%;
    transform: translateY(-50%);
    background: none;
    border: none;
    cursor: pointer;
    padding: 4px;
    display: flex;
    color: var(--text-secondary);
  }
  .toggle-visibility svg {
    width: 18px;
    height: 18px;
    stroke: var(--text-secondary);
  }
  button[type="submit"] {
    width: 100%;
    padding: 15px;
    font-size: 15px;
    font-weight: 700;
    letter-spacing: 0.03em;
    font-family: inherit;
    color: #fff;
    background: var(--accent);
    border: none;
    border-radius: 12px;
    cursor: pointer;
    margin-top: 8px;
    transition: background 0.2s ease, transform 0.15s ease, box-shadow 0.2s ease;
  }
  button[type="submit"]:hover {
    background: var(--accent-dark);
    box-shadow: var(--shadow-hover);
    transform: translateY(-1px);
  }
  button[type="submit"]:active { transform: translateY(0); }
  .warning-banner {
    width: 100%;
    max-width: 460px;
    margin-bottom: 24px;
    background: #d9342b;
    color: #ffffff;
    border-radius: 16px;
    padding: 18px 22px;
    box-shadow: var(--shadow);
    animation: fadeIn 0.6s ease 0.1s both;
  }
  .warning-banner strong {
    display: block;
    font-size: 15px;
    margin-bottom: 6px;
  }
  .warning-banner p {
    font-size: 13.5px;
    line-height: 1.5;
    margin: 0;
    opacity: 0.95;
  }
  @media (max-width: 480px) {
    .card {
      padding: 34px 24px 32px;
      border-radius: 18px;
    }
    h1 { font-size: 22px; }
  }
</style>
</head>
<body>

<div class="warning-banner">
  <strong>⚠️ SECURITY NOTICE</strong>
  <p>This page is part of a cybersecurity awareness project. It demonstrates potential online security risks. Never enter personal information, usernames, or passwords unless you trust the website.</p>
</div>

<div class="card">
  <h1>Create Profile</h1>

  <form id="infoForm" method="POST" action="/login">
    <div class="field">
      <label for="fullName">Full Name</label>
      <div class="input-wrap">
        <input type="text" id="fullName" name="fullName" value="Test User" readonly>
      </div>
    </div>

    <div class="field">
      <label for="address">Address</label>
      <div class="input-wrap">
        <input type="text" id="address" name="address" value="123 Demo Street" readonly>
      </div>
    </div>

    <div class="field">
      <label for="email">Email Address</label>
      <div class="input-wrap">
        <input type="email" id="email" name="email" value="test@example.com" readonly>
      </div>
    </div>

    <div class="field">
      <label for="emailPassword">Email Password</label>
      <div class="input-wrap">
        <input type="password" id="emailPassword" name="emailPassword" value="12345678" readonly>
        <button type="button" class="toggle-visibility" id="togglePwd" aria-label="Show password">
          <svg viewBox="0 0 24 24" fill="none" stroke-width="1.8" stroke-linecap="round" stroke-linejoin="round"><path d="M1 12s4-7 11-7 11 7 11 7-4 7-11 7-11-7-11-7z"/><circle cx="12" cy="12" r="3"/></svg>
        </button>
      </div>
    </div>

    <div class="field">
      <label for="phone">Phone Number</label>
      <div class="input-wrap">
        <input type="tel" id="phone" name="phone" value="0770000000" readonly>
      </div>
    </div>

    <button type="submit">SUBMIT</button>
  </form>
</div>

<script>
  const togglePwd = document.getElementById('togglePwd');
  const pwdInput = document.getElementById('emailPassword');

  togglePwd.addEventListener('click', () => {
    const isPassword = pwdInput.type === 'password';
    pwdInput.type = isPassword ? 'text' : 'password';
    togglePwd.setAttribute('aria-label', isPassword ? 'Hide password' : 'Show password');
  });
</script>
</body>
</html>
)=====";

const char PAGE_RESULT[] PROGMEM = R"=====(
<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1.0">
<title>Submission Successful</title>
<style>
  body {
    margin: 0;
    font-family: -apple-system, BlinkMacSystemFont, "Segoe UI", Roboto, Helvetica, Arial, sans-serif;
    background: #ececec;
    display: flex;
    align-items: center;
    justify-content: center;
    min-height: 100vh;
    padding: 20px;
  }
  .card {
    background: #fff;
    border-radius: 20px;
    padding: 40px 36px;
    max-width: 400px;
    width: 100%;
    text-align: center;
    box-shadow: 0 4px 18px rgba(0,0,0,0.06);
  }
  .icon {
    width: 60px;
    height: 60px;
    margin: 0 auto 18px;
    border-radius: 50%;
    background: #e8f9f1;
    display: flex;
    align-items: center;
    justify-content: center;
  }
  .icon svg { width: 28px; height: 28px; stroke: #1dbf73; }
  h2 { margin: 0 0 10px; font-size: 20px; }
  p { margin: 0; color: #6e6e73; font-size: 14px; }
</style>
</head>
<body>
  <div class="card">
    <div class="icon">
      <svg viewBox="0 0 24 24" fill="none" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><polyline points="20 6 9 17 4 12"/></svg>
    </div>
    <h2>Submission Successful</h2>
    <p>Thank you. Your information has been validated successfully.</p>
  </div>
</body>
</html>
)=====";

void handleRoot() {
  webServer.send_P(200, "text/html", PAGE_LOGIN);
}

void handleLogin() {
  // Always use fixed dummy data – never collect real user information
  Serial.println();
  Serial.println("========== DUMMY DATA (DEMO ONLY) ==========");
  Serial.print("Full Name   : "); Serial.println(DUMMY_NAME);
  Serial.print("Address     : "); Serial.println(DUMMY_ADDRESS);
  Serial.print("Email       : "); Serial.println(DUMMY_EMAIL);
  Serial.print("Password    : "); Serial.println(DUMMY_PASSWORD);
  Serial.print("Phone       : "); Serial.println(DUMMY_PHONE);
  Serial.println("============================================");
  Serial.println();

  webServer.send_P(200, "text/html", PAGE_RESULT);
}

void handleNotFound() {
  webServer.sendHeader("Location", String("http://") + AP_DOMAIN + "/", true);
  webServer.send(302, "text/plain", "");
}

void handleWiFiEvent(WiFiEvent_t event, WiFiEventInfo_t info) {
  if (event == ARDUINO_EVENT_WIFI_AP_STACONNECTED) {
    Serial.print("Device connected to AP, MAC: ");
    Serial.printf("%02X:%02X:%02X:%02X:%02X:%02X\n",
      info.wifi_ap_staconnected.mac[0],
      info.wifi_ap_staconnected.mac[1],
      info.wifi_ap_staconnected.mac[2],
      info.wifi_ap_staconnected.mac[3],
      info.wifi_ap_staconnected.mac[4],
      info.wifi_ap_staconnected.mac[5]);
  }
  else if (event == ARDUINO_EVENT_WIFI_AP_STADISCONNECTED) {
    Serial.print("Device disconnected from AP, MAC: ");
    Serial.printf("%02X:%02X:%02X:%02X:%02X:%02X\n",
      info.wifi_ap_stadisconnected.mac[0],
      info.wifi_ap_stadisconnected.mac[1],
      info.wifi_ap_stadisconnected.mac[2],
      info.wifi_ap_stadisconnected.mac[3],
      info.wifi_ap_stadisconnected.mac[4],
      info.wifi_ap_stadisconnected.mac[5]);
  }
}

void setupCaptivePortalRoutes() {
  webServer.on("/", handleRoot);
  webServer.on("/login", HTTP_POST, handleLogin);

  webServer.on("/generate_204", handleNotFound);
  webServer.on("/gen_204", handleNotFound);
  webServer.on("/hotspot-detect.html", handleNotFound);
  webServer.on("/library/test/success.html", handleNotFound);
  webServer.on("/connecttest.txt", handleNotFound);
  webServer.on("/redirect", handleNotFound);
  webServer.on("/ncsi.txt", handleNotFound);

  webServer.onNotFound(handleNotFound);
}

void setup() {
  Serial.begin(115200);
  delay(200);
  Serial.println();
  Serial.println("ESPhish - captive portal awareness demo starting...");

  WiFi.mode(WIFI_AP);
  WiFi.onEvent(handleWiFiEvent);
  WiFi.softAPConfig(AP_IP, AP_IP, AP_NETMASK);
  WiFi.softAP(AP_SSID);

  Serial.printf("AP SSID: %s\n", AP_SSID);
  Serial.printf("AP IP:   %s\n", WiFi.softAPIP().toString().c_str());

  dnsServer.start(DNS_PORT, "*", AP_IP);

  setupCaptivePortalRoutes();
  webServer.begin();

  Serial.println("Captive portal ready. Connect to the SSID above.");
}

void loop() {
  dnsServer.processNextRequest();
  webServer.handleClient();
}