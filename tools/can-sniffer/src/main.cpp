// Listen-only CAN sniffer for the Autosport Labs ESP32-CAN-X2.
//
// - CAN1 (ESP32-S3 TWAI)  : default 500 kbit/s  (BMW PT-CAN)
// - CAN2 (MCP2515 on SPI) : default 100 kbit/s  (BMW K-CAN)
// - Both controllers run in listen-only mode. This firmware never transmits:
//   the TWAI transmit queue has length 0 and the MCP2515 is put in listen-only
//   mode, so it does not even acknowledge frames.
// - Output over USB serial (115200, the baud setting is ignored by native USB),
//   one frame per line in can-utils "candump -L" style:
//       (12.345678) can0 0A8#3C3B0230021F0302
//   Lines starting with '#' are status or marker lines, not frames.
//
// Serial commands (end with newline):
//   b1 <kbps>   set CAN1 bit rate (100, 125, 250, 500, 1000)
//   b2 <kbps>   set CAN2 bit rate
//   scan1       try rates on CAN1 and report the first one that sees traffic
//   scan2       same for CAN2
//   stats       print counters now
//   mark        insert a marker line (same as pressing the BOOT button)
//
// Status: written without hardware access, not yet compiled or run on a board.

#include <Arduino.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <SPI.h>
#include <driver/twai.h>
#include <esp_timer.h>
#include <mcp_can.h>

// Pin map: same as ESP32-S3-CANBUS-Gateway src/hw/board_pins.h
#define PIN_CAN1_RX 6
#define PIN_CAN1_TX 7
#define PIN_CAN2_CS 10
#define PIN_CAN2_MOSI 11
#define PIN_CAN2_SCK 12
#define PIN_CAN2_MISO 13
#define PIN_CAN2_INT 3
#define PIN_STATUS_LED 2
#define PIN_MARK_BUTTON 0  // BOOT button

static uint16_t kbps1 = 500;
static uint16_t kbps2 = 100;
static bool up1 = false;
static bool up2 = false;

static SPIClass mcpSpi(HSPI);
static MCP_CAN* mcp = nullptr;

static uint32_t rx1 = 0, rx2 = 0;
static uint32_t scanCount = 0;
static bool scanning = false;
static uint32_t markNo = 0;

// ------------------------------------------------------------------ output

static char outbuf[6144];
static size_t outlen = 0;

static void flushOut() {
  if (outlen) {
    Serial.write(reinterpret_cast<const uint8_t*>(outbuf), outlen);
    outlen = 0;
  }
}

static void putText(const char* s) {
  size_t n = strlen(s);
  if (outlen + n >= sizeof(outbuf)) flushOut();
  if (n >= sizeof(outbuf)) return;
  memcpy(outbuf + outlen, s, n);
  outlen += n;
}

static void putInfo(const char* fmt, ...) __attribute__((format(printf, 1, 2)));
static void putInfo(const char* fmt, ...) {
  char line[160];
  va_list ap;
  va_start(ap, fmt);
  vsnprintf(line, sizeof(line), fmt, ap);
  va_end(ap);
  putText(line);
}

static void emitFrame(int ch, uint32_t id, bool ext, bool rtr, uint8_t dlc, const uint8_t* d) {
  if (ch == 0) rx1++; else rx2++;
  if (scanning) { scanCount++; return; }

  char line[96];
  uint64_t t = (uint64_t)esp_timer_get_time();
  int n = snprintf(line, sizeof(line), "(%llu.%06llu) can%d ",
                   (unsigned long long)(t / 1000000ULL),
                   (unsigned long long)(t % 1000000ULL), ch);
  if (ext) n += snprintf(line + n, sizeof(line) - n, "%08lX#", (unsigned long)id);
  else     n += snprintf(line + n, sizeof(line) - n, "%03lX#", (unsigned long)id);
  if (rtr) {
    n += snprintf(line + n, sizeof(line) - n, "R");
  } else {
    for (uint8_t i = 0; i < dlc && i < 8; i++)
      n += snprintf(line + n, sizeof(line) - n, "%02X", d[i]);
  }
  snprintf(line + n, sizeof(line) - n, "\n");
  putText(line);
}

// ------------------------------------------------------------- CAN1 (TWAI)

static bool timingFor(uint16_t kbps, twai_timing_config_t* t) {
  switch (kbps) {
    case 1000: *t = TWAI_TIMING_CONFIG_1MBITS(); return true;
    case 500:  *t = TWAI_TIMING_CONFIG_500KBITS(); return true;
    case 250:  *t = TWAI_TIMING_CONFIG_250KBITS(); return true;
    case 125:  *t = TWAI_TIMING_CONFIG_125KBITS(); return true;
    case 100:  // 80 MHz source: 80/40 = 2 MHz, 20 time quanta per bit
      t->brp = 40; t->tseg_1 = 15; t->tseg_2 = 4; t->sjw = 3;
      t->triple_sampling = false;
      return true;
    default: return false;
  }
}

static bool startCan1(uint16_t kbps) {
  if (up1) { twai_stop(); twai_driver_uninstall(); up1 = false; }
  twai_timing_config_t t;
  if (!timingFor(kbps, &t)) return false;
  twai_general_config_t g = TWAI_GENERAL_CONFIG_DEFAULT(
      (gpio_num_t)PIN_CAN1_TX, (gpio_num_t)PIN_CAN1_RX, TWAI_MODE_LISTEN_ONLY);
  g.rx_queue_len = 256;
  g.tx_queue_len = 0;  // no transmit queue at all
  twai_filter_config_t f = TWAI_FILTER_CONFIG_ACCEPT_ALL();
  if (twai_driver_install(&g, &t, &f) != ESP_OK) return false;
  if (twai_start() != ESP_OK) { twai_driver_uninstall(); return false; }
  up1 = true;
  kbps1 = kbps;
  return true;
}

static void pollCan1() {
  if (!up1) return;
  twai_message_t m;
  int guard = 0;
  while (guard++ < 64 && twai_receive(&m, 0) == ESP_OK) {
    uint8_t dlc = m.data_length_code > 8 ? 8 : m.data_length_code;
    emitFrame(0, m.identifier, m.extd, m.rtr, dlc, m.data);
  }
  twai_status_info_t s;
  if (twai_get_status_info(&s) == ESP_OK && s.state == TWAI_STATE_BUS_OFF) {
    twai_initiate_recovery();
  } else if (twai_get_status_info(&s) == ESP_OK && s.state == TWAI_STATE_STOPPED) {
    twai_start();
  }
}

// ---------------------------------------------------------- CAN2 (MCP2515)

static bool startCan2(uint16_t kbps) {
  uint8_t speed;
  switch (kbps) {
    case 1000: speed = CAN_1000KBPS; break;
    case 500:  speed = CAN_500KBPS; break;
    case 250:  speed = CAN_250KBPS; break;
    case 125:  speed = CAN_125KBPS; break;
    case 100:  speed = CAN_100KBPS; break;
    default: return false;
  }
  mcpSpi.begin(PIN_CAN2_SCK, PIN_CAN2_MISO, PIN_CAN2_MOSI, PIN_CAN2_CS);
  if (!mcp) mcp = new MCP_CAN(&mcpSpi, PIN_CAN2_CS);
  pinMode(PIN_CAN2_INT, INPUT);
  // MCP_ANY: masks and filters off, receive everything.
  if (mcp->begin(MCP_ANY, speed, MCP_16MHZ) != CAN_OK) { up2 = false; return false; }
  // 0x60 = MCP2515 listen-only mode (no ACK, no transmit).
  if (mcp->setMode(0x60) != 0) { up2 = false; return false; }
  up2 = true;
  kbps2 = kbps;
  return true;
}

static void pollCan2() {
  if (!up2) return;
  int guard = 0;
  while (guard++ < 16 && digitalRead(PIN_CAN2_INT) == LOW) {
    unsigned long id = 0;
    byte len = 0;
    byte buf[8] = {0};
    if (mcp->readMsgBuf(&id, &len, buf) != CAN_OK) break;
    bool ext = (id & 0x80000000UL) != 0;
    bool rtr = (id & 0x40000000UL) != 0;
    uint32_t cid = ext ? (id & 0x1FFFFFFFUL) : (id & 0x7FFUL);
    emitFrame(1, cid, ext, rtr, len > 8 ? 8 : len, buf);
  }
}

// ----------------------------------------------------------------- commands

static bool startBus(int ch, uint16_t kbps) {
  return ch == 0 ? startCan1(kbps) : startCan2(kbps);
}

static void pollBus(int ch) {
  if (ch == 0) pollCan1(); else pollCan2();
}

static void scanBus(int ch) {
  static const uint16_t rates[] = {500, 100, 250, 125, 1000};
  flushOut();
  for (uint16_t r : rates) {
    if (!startBus(ch, r)) { putInfo("# scan can%d %u kbit/s: start failed\n", ch, r); continue; }
    scanning = true;
    scanCount = 0;
    uint32_t t0 = millis();
    while (millis() - t0 < 600) { pollBus(ch); delay(1); }
    scanning = false;
    putInfo("# scan can%d %u kbit/s: %lu frames in 600 ms\n", ch, r, (unsigned long)scanCount);
    if (scanCount >= 5) {
      putInfo("# scan can%d: using %u kbit/s\n", ch, r);
      flushOut();
      return;
    }
  }
  putInfo("# scan can%d: no traffic at any rate; check wiring and that the bus is awake\n", ch);
  startBus(ch, ch == 0 ? 500 : 100);
  flushOut();
}

static void printStats() {
  uint32_t missed = 0, overrun = 0;
  if (up1) {
    twai_status_info_t s;
    if (twai_get_status_info(&s) == ESP_OK) { missed = s.rx_missed_count; overrun = s.rx_overrun_count; }
  }
  putInfo("# stat t=%lus can0=%s@%u rx=%lu missed=%lu overrun=%lu can1=%s@%u rx=%lu\n",
          (unsigned long)(millis() / 1000),
          up1 ? "up" : "DOWN", kbps1, (unsigned long)rx1, (unsigned long)missed, (unsigned long)overrun,
          up2 ? "up" : "DOWN", kbps2, (unsigned long)rx2);
}

static void marker() {
  markNo++;
  uint64_t t = (uint64_t)esp_timer_get_time();
  putInfo("# MARK %lu (%llu.%06llu)\n", (unsigned long)markNo,
          (unsigned long long)(t / 1000000ULL), (unsigned long long)(t % 1000000ULL));
}

static void handleCommand(char* cmd) {
  while (*cmd == ' ') cmd++;
  if (!strncmp(cmd, "b1 ", 3) || !strncmp(cmd, "b2 ", 3)) {
    int ch = cmd[1] == '1' ? 0 : 1;
    uint16_t r = (uint16_t)atoi(cmd + 3);
    bool ok = startBus(ch, r);
    putInfo("# can%d %u kbit/s %s\n", ch, r, ok ? "ok" : "FAILED");
  } else if (!strcmp(cmd, "scan1")) scanBus(0);
  else if (!strcmp(cmd, "scan2")) scanBus(1);
  else if (!strcmp(cmd, "stats")) printStats();
  else if (!strcmp(cmd, "mark")) marker();
  else if (*cmd) putInfo("# unknown command: %s\n", cmd);
}

static void readCommands() {
  static char buf[48];
  static size_t n = 0;
  while (Serial.available()) {
    char c = (char)Serial.read();
    if (c == '\r') continue;
    if (c == '\n') { buf[n] = 0; handleCommand(buf); n = 0; }
    else if (n < sizeof(buf) - 1) buf[n++] = c;
  }
}

// -------------------------------------------------------------------- setup

void setup() {
  pinMode(PIN_STATUS_LED, OUTPUT);
  pinMode(PIN_MARK_BUTTON, INPUT_PULLUP);
  Serial.begin(115200);
  Serial.setTxTimeoutMs(5);  // never stall the bus reader if no host is attached
  delay(1500);               // give the host time to open the port

  bool a = startCan1(kbps1);
  bool b = startCan2(kbps2);
  putInfo("# sniffer v1 listen-only (never transmits)\n");
  putInfo("# can0 TWAI %u kbit/s: %s | can1 MCP2515 %u kbit/s: %s\n",
          kbps1, a ? "ok" : "FAILED", kbps2, b ? "ok" : "FAILED");
  flushOut();
}

void loop() {
  static uint32_t lastFlush = 0, lastStat = 0, lastMark = 0, lastLed = 0;
  static uint32_t lastRx = 0;

  pollCan1();
  pollCan2();
  readCommands();

  uint32_t now = millis();
  if (digitalRead(PIN_MARK_BUTTON) == LOW && now - lastMark > 400) { lastMark = now; marker(); }
  if (outlen > 4096 || (outlen && now - lastFlush >= 5)) { flushOut(); lastFlush = now; }
  if (now - lastStat >= 2000) { lastStat = now; printStats(); }
  if (now - lastLed >= 100) {
    lastLed = now;
    uint32_t total = rx1 + rx2;
    digitalWrite(PIN_STATUS_LED, total != lastRx ? !digitalRead(PIN_STATUS_LED) : LOW);
    lastRx = total;
  }
}
