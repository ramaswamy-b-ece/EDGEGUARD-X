// ============================================================
// ESP32-S3 EDGE AI PREDICTIVE MAINTENANCE
// FULL VERSION - RPM CORRECTED
//
// Edge Impulse Data Forwarder mode: 4 numeric values only (T, Current, Vibration, RPM).
// The 15-field diagnostic CSV is intentionally disabled on the same COM7 port.
//
// 1. Temperature
// 2. Current
// 3. Vibration
// 4. RPM
// 5. Motor State
// 6. Mode
// 7. Status
// 8. Health
// 9. RUL
// 10. Fault
// 11. Fault Part
// 12. Severity
// 13. Action
// 14. Sample
// 15. Time
//
// ============================================================
// STATUS LOGIC
//
// TEMPERATURE
// <= 33 C       = NORMAL
// >33 to <37 C  = WARNING
// >=37 C        = CRITICAL
//
// CURRENT
// <2.5 A        = NORMAL
// 2.5 to <4 A   = WARNING
// >=4 A         = CRITICAL
//
// VIBRATION
// <12           = NORMAL
// 12 to <20     = WARNING
// >=20          = CRITICAL
//
// RPM - PROVISIONAL RS775 5-6K RANGE
//
// 0-3000 RPM     = NORMAL
// 3001-6000 RPM  = WARNING
// 6001-10000 RPM = CRITICAL
// >10000 RPM     = INVALID / SENSOR FAULT
//
// RPM CORRECTION
// - Hall pulse noise filtering
// - Accurate elapsed-time RPM calculation
// - Impossible RPM rejection
// - Zero RPM detection while motor is ON
//
// MOTOR LOGIC
// NORMAL  -> MOTOR ON
// WARNING -> MOTOR ON
// FAULT   -> MOTOR OFF
//
// ONLINE  -> Blynk + Physical Push Button
// OFFLINE -> Physical Push Button
//
// FAULT ALWAYS HAS PRIORITY
//
// CSV
// 1 sample / second
// ============================================================


// ============================================================
// BLYNK
// ============================================================

#define BLYNK_TEMPLATE_ID "TMPL3kdqAtXlK"
#define BLYNK_TEMPLATE_NAME "pdm1"
#define BLYNK_AUTH_TOKEN "PASTE_YOUR_NEW_BLYNK_AUTH_TOKEN_HERE"


// ============================================================
// DATA FORWARDER SERIAL MODE
// ============================================================
// The Edge Impulse Data Forwarder must receive ONLY numeric CSV
// sensor rows. All normal/debug Serial output is suppressed.
// Raw sensor CSV is sent through DFRawSerial.

HardwareSerial &DFRawSerial = Serial;

// ============================================================
// EDGE IMPULSE MODE
// 1 = Data Forwarder on COM7 (numeric CSV ONLY)
// 0 = Local Edge Impulse inference + readable Serial output
// IMPORTANT: Do not use Serial Monitor and Data Forwarder at the
// same time on COM7.
// ============================================================
#define EI_DATA_FORWARDER_MODE 1

// FINAL SAFE CONFIGURATION:
// 1 = Edge Impulse Data Forwarder on COM7. USB Serial carries ONLY 4 numeric values.
// 0 = local inference / readable Serial output. Do NOT run Data Forwarder in this mode.

class DFSerialProxy {
public:
  // In Data Forwarder mode this proxy is SILENT. This is critical:
  // COM7/USB Serial must contain ONLY the 4 numeric Edge Impulse values.
  // In local inference mode it forwards readable logs to Serial.
  void begin(unsigned long baud) {
#if !EI_DATA_FORWARDER_MODE
    Serial.begin(baud);
#else
    (void)baud;
#endif
  }

  operator bool() const { return true; }

  void print(unsigned char v) {
#if !EI_DATA_FORWARDER_MODE
    Serial.print(v);
#else
    (void)v;
#endif
  }
  void print(unsigned short v) {
#if !EI_DATA_FORWARDER_MODE
    Serial.print(v);
#else
    (void)v;
#endif
  }
  void print(unsigned int v) {
#if !EI_DATA_FORWARDER_MODE
    Serial.print(v);
#else
    (void)v;
#endif
  }
  void print(unsigned long v) {
#if !EI_DATA_FORWARDER_MODE
    Serial.print(v);
#else
    (void)v;
#endif
  }
  void print(char v) {
#if !EI_DATA_FORWARDER_MODE
    Serial.print(v);
#else
    (void)v;
#endif
  }
  void print(short v) {
#if !EI_DATA_FORWARDER_MODE
    Serial.print(v);
#else
    (void)v;
#endif
  }
  void print(int v) {
#if !EI_DATA_FORWARDER_MODE
    Serial.print(v);
#else
    (void)v;
#endif
  }
  void print(long v) {
#if !EI_DATA_FORWARDER_MODE
    Serial.print(v);
#else
    (void)v;
#endif
  }
  void print(float v) {
#if !EI_DATA_FORWARDER_MODE
    Serial.print(v);
#else
    (void)v;
#endif
  }
  void print(double v) {
#if !EI_DATA_FORWARDER_MODE
    Serial.print(v);
#else
    (void)v;
#endif
  }
  void print(bool v) {
#if !EI_DATA_FORWARDER_MODE
    Serial.print(v);
#else
    (void)v;
#endif
  }
  void print(const char *v) {
#if !EI_DATA_FORWARDER_MODE
    Serial.print(v);
#else
    (void)v;
#endif
  }
  void print(const __FlashStringHelper *v) {
#if !EI_DATA_FORWARDER_MODE
    Serial.print(v);
#else
    (void)v;
#endif
  }
  template <typename T> void print(T v, int digits) {
#if !EI_DATA_FORWARDER_MODE
    Serial.print(v, digits);
#else
    (void)v; (void)digits;
#endif
  }

  void println(unsigned char v) {
#if !EI_DATA_FORWARDER_MODE
    Serial.println(v);
#else
    (void)v;
#endif
  }
  void println(unsigned short v) {
#if !EI_DATA_FORWARDER_MODE
    Serial.println(v);
#else
    (void)v;
#endif
  }
  void println(unsigned int v) {
#if !EI_DATA_FORWARDER_MODE
    Serial.println(v);
#else
    (void)v;
#endif
  }
  void println(unsigned long v) {
#if !EI_DATA_FORWARDER_MODE
    Serial.println(v);
#else
    (void)v;
#endif
  }
  void println(char v) {
#if !EI_DATA_FORWARDER_MODE
    Serial.println(v);
#else
    (void)v;
#endif
  }
  void println(short v) {
#if !EI_DATA_FORWARDER_MODE
    Serial.println(v);
#else
    (void)v;
#endif
  }
  void println(int v) {
#if !EI_DATA_FORWARDER_MODE
    Serial.println(v);
#else
    (void)v;
#endif
  }
  void println(long v) {
#if !EI_DATA_FORWARDER_MODE
    Serial.println(v);
#else
    (void)v;
#endif
  }
  void println(float v) {
#if !EI_DATA_FORWARDER_MODE
    Serial.println(v);
#else
    (void)v;
#endif
  }
  void println(double v) {
#if !EI_DATA_FORWARDER_MODE
    Serial.println(v);
#else
    (void)v;
#endif
  }
  void println(bool v) {
#if !EI_DATA_FORWARDER_MODE
    Serial.println(v);
#else
    (void)v;
#endif
  }
  void println(const char *v) {
#if !EI_DATA_FORWARDER_MODE
    Serial.println(v);
#else
    (void)v;
#endif
  }
  void println(const __FlashStringHelper *v) {
#if !EI_DATA_FORWARDER_MODE
    Serial.println(v);
#else
    (void)v;
#endif
  }
  template <typename T> void println(T v, int digits) {
#if !EI_DATA_FORWARDER_MODE
    Serial.println(v, digits);
#else
    (void)v; (void)digits;
#endif
  }
  void println() {
#if !EI_DATA_FORWARDER_MODE
    Serial.println();
#endif
  }

  template <typename... Args> void printf(const char *fmt, Args... args) {
#if !EI_DATA_FORWARDER_MODE
    Serial.printf(fmt, args...);
#else
    (void)fmt;
    (void)sizeof...(args);
#endif
  }

  template <typename... Args> size_t write(Args... args) {
#if !EI_DATA_FORWARDER_MODE
    return Serial.write(args...);
#else
    (void)sizeof...(args);
    return 0;
#endif
  }
};

DFSerialProxy DFSerial;

#define BLYNK_PRINT DFSerial
#include <WiFi.h>
#include <BlynkSimpleEsp32.h>

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SH110X.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_ADXL345_U.h>

#include <OneWire.h>
#include <DallasTemperature.h>
#include <math.h>
#include <string.h>
#include <edge_ai_inferencing.h>


// ============================================================
// WIFI
// ============================================================

// Replace with your Wi-Fi details

char ssid[] = "YOUR_WIFI_SSID";
char pass[] = "YOUR_WIFI_PASSWORD";


// ===========================================================
// PIN DEFINITIONS
// ============================================================

#define SDA_PIN       8
#define SCL_PIN       9

#define TEMP_PIN      4
#define CURRENT_PIN   1
#define HALL_PIN      11

#define GREEN_LED     5
#define YELLOW_LED    6
#define RED_LED       10

#define BUTTON_PIN    21

#define RELAY_PIN     42

#define BUZZER_PIN    7

// BTS7960
#define BTS_RPWM      12
#define BTS_LPWM      13
#define BTS_REN       16
#define BTS_LEN       17

#define MOTOR_SPEED   180

#define PWM_FREQ      1000
#define PWM_RES       8


// ============================================================
// RELAY
// ============================================================

#define RELAY_ON      LOW
#define RELAY_OFF     HIGH


// ============================================================
// OLED
// ============================================================

#define SCREEN_WIDTH   128
#define SCREEN_HEIGHT  64
#define OLED_ADDRESS   0x3C

Adafruit_SH1106G display(
  SCREEN_WIDTH,
  SCREEN_HEIGHT,
  &Wire,
  -1
);


// ============================================================
// ADXL345
// ============================================================

Adafruit_ADXL345_Unified accel =
  Adafruit_ADXL345_Unified(12345);


// ============================================================
// DS18B20
// ============================================================

OneWire oneWire(TEMP_PIN);

DallasTemperature temperatureSensor(
  &oneWire
);


// ============================================================
// ACS712
// ============================================================

#define ACS712_SENSITIVITY  0.185  // ACS712 5A version = 185 mV/A

// ACS712 OUT -> 10k/10k voltage divider -> ESP32 ADC
#define DIVIDER_RATIO       0.5000

#define CURRENT_SAMPLES     300

// Calibrated zero point at the ESP32 ADC input.
uint16_t zeroADCraw = 0;
float zeroADCmV = 0.0;


// ============================================================
// TEMPERATURE THRESHOLDS
// ============================================================

#define TEMP_NORMAL_MAX     40.0
#define TEMP_FAULT_MIN      50.0


// ============================================================
// CURRENT THRESHOLDS
// ============================================================

#define CURRENT_NORMAL_MAX  2.5
#define CURRENT_FAULT_MIN   4.0


// ============================================================
// VIBRATION THRESHOLDS
// ============================================================

#define VIB_NORMAL_MAX      12.0
#define VIB_FAULT_MIN       20.0


// ============================================================
// RPM THRESHOLDS
// ============================================================

#define RPM_NORMAL_MIN       2500
#define RPM_NORMAL_MAX       30000

#define RPM_WARNING_MIN      3000
#define RPM_WARNING_MAX      8000

#define RPM_CRITICAL_MAX     30001

#define RPM_HIGH_FAULT_MIN   30002

// IMPORTANT:
// One Hall pulse = one revolution.
// Change this if your Hall arrangement produces
// multiple pulses for every revolution.
#define HALL_PULSES_PER_REV    1.0


// ============================================================
// HALL RPM - CORRECTED
// ============================================================

// Number of valid Hall pulses
volatile uint32_t pulseCount = 0;

// Time of previous accepted Hall pulse
volatile uint32_t lastHallPulseUs = 0;

// RPM calculation timer
unsigned long lastRPMTime = 0;

// Current RPM
float rpm = 0.0;

// ------------------------------------------------------------
// Noise filter
// ------------------------------------------------------------
//
// 2 ms minimum pulse interval.
//
// At 6000 RPM with 1 pulse/revolution:
//
// 6000 RPM = 100 pulses/second
// Pulse interval = approximately 10 ms
//
// Therefore 2 ms safely rejects very fast noise pulses.
//
const uint32_t HALL_MIN_PULSE_US = 2000;


// ------------------------------------------------------------
// Real-time RPM monitoring
// ------------------------------------------------------------
//
// A 15-second RPM sensor response/detection window is used after motor ON.
// Temperature/current/vibration are monitored immediately.
// After 5 seconds, RPM is evaluated from actual Hall pulses in 1-second windows.
//
bool rpmCheckEnabled = false;

// RPM sensor response/detection window after motor ON.
// Temperature/current/vibration are monitored immediately.
// Only RPM fault evaluation is held for these 15 seconds.
const unsigned long RPM_STARTUP_WINDOW_MS = 5000UL;
unsigned long motorStartTime = 0;

// RPM fault protection
bool rpmLowFaultLatched = false;
bool rpmHighFaultLatched = false;
uint8_t rpmZeroCount = 0;
uint8_t rpmCriticalCount = 0;
uint8_t rpmInvalidCount = 0;

// One bad measurement window is enough to report a critical
// RPM condition. This keeps the diagnosis real-time.
//
const uint8_t RPM_ZERO_FAULT_COUNT = 3;
const uint8_t RPM_CRITICAL_FAULT_COUNT = 3;
const uint8_t RPM_INVALID_FAULT_COUNT = 3;


// ============================================================
// SENSOR VARIABLES
// ============================================================

float temperature = 0.0;

float current = 0.0;


float vibrationMagnitude = 0.0;


extern bool motorCommand;

// ============================================================
// EDGE IMPULSE LIVE INFERENCE + AUTOMATIC 10-SECOND ACQUISITION
// Model inference window remains 5 seconds; Data Forwarder sample window is 10 seconds.
// ============================================================
// Model axes order (must match Edge Impulse):
// Temperature_C, Current_A, Vibration, RPM
// 1 Hz x 5 seconds x 4 axes = 20 raw values.
// The rolling window advances by one sample every second.

static constexpr size_t EI_RAW_FEATURE_COUNT = 20;
static float ei_live_features[EI_RAW_FEATURE_COUNT] = {0};
static uint8_t ei_sample_count = 0;
static unsigned long ei_last_sample_time = 0;
static bool ei_frame_size_warning_printed = false;

// Edge Impulse Data Forwarder groups 1 Hz rows into 10-second samples.
// 10 rows = 10 seconds. No extra text is sent over COM7.
static constexpr uint8_t EI_ACQ_ROWS_PER_SAMPLE = 10;
static uint8_t ei_acq_row_count = 0;

int ei_raw_feature_get_data(size_t offset, size_t length, float *out_ptr)
{
  if (offset + length > EI_RAW_FEATURE_COUNT) {
    return -1;
  }

  memcpy(out_ptr,
         ei_live_features + offset,
         length * sizeof(float));
  return 0;
}

void resetEdgeImpulseBuffer()
{
  memset(ei_live_features, 0, sizeof(ei_live_features));
  ei_sample_count = 0;
  ei_acq_row_count = 0;
}

void printEdgeImpulseResult(const ei_impulse_result_t &result)
{
  ei_printf("\n--- Edge Impulse prediction ---\n");

  for (uint16_t i = 0; i < EI_CLASSIFIER_LABEL_COUNT; i++) {
    ei_printf("%s: %.5f\n",
              ei_classifier_inferencing_categories[i],
              result.classification[i].value);
  }

#if EI_CLASSIFIER_HAS_ANOMALY
  ei_printf("Anomaly: %.5f\n", result.anomaly);
#endif

  ei_printf("Timing: DSP %d ms, inference %d ms, anomaly %d ms\n",
            result.timing.dsp,
            result.timing.classification,
            result.timing.anomaly);
}

void runEdgeImpulseInference()
{
#if EI_DATA_FORWARDER_MODE
  // In Data Forwarder mode, COM7 must contain numeric CSV only.
  // Therefore onboard prediction text is intentionally disabled.
  return;
#else
  if (EI_CLASSIFIER_DSP_INPUT_FRAME_SIZE != EI_RAW_FEATURE_COUNT) {
    if (!ei_frame_size_warning_printed) {
      ei_printf("ERROR: Model frame size is %lu, but this integration supplies %lu raw values.\n",
                (unsigned long)EI_CLASSIFIER_DSP_INPUT_FRAME_SIZE,
                (unsigned long)EI_RAW_FEATURE_COUNT);
      ei_frame_size_warning_printed = true;
    }
    return;
  }

  signal_t signal;
  signal.total_length = EI_RAW_FEATURE_COUNT;
  signal.get_data = &ei_raw_feature_get_data;

  ei_impulse_result_t result = {0};
  EI_IMPULSE_ERROR res = run_classifier(&signal, &result, false);

  if (res != EI_IMPULSE_OK) {
    ei_printf("ERROR: run_classifier failed (%d)\n", res);
    return;
  }

  printEdgeImpulseResult(result);
#endif
}

void collectEdgeImpulseSample()
{
  // Collect model data only while the motor is commanded ON.
  // This prevents OFF-state readings from filling the motor model window.
  if (!motorCommand) {
    resetEdgeImpulseBuffer();
    ei_last_sample_time = millis();
    return;
  }

  unsigned long now = millis();
  if (now - ei_last_sample_time < 1000UL) {
    return;
  }
  ei_last_sample_time = now;

  // Data Forwarder acquisition counter: 10 rows at 1 Hz = one automatic 10-second sample.
  ei_acq_row_count++;
  if (ei_acq_row_count > EI_ACQ_ROWS_PER_SAMPLE) {
    ei_acq_row_count = 1;
  }

  // One sample = four values, in the exact training-axis order.
  float new_sample[4] = {
    temperature,
    current,
    vibrationMagnitude,
    rpm
  };

  if (ei_sample_count < 5) {
    size_t base = (size_t)ei_sample_count * 4;
    memcpy(ei_live_features + base,
           new_sample,
           sizeof(new_sample));
    ei_sample_count++;
  }
  else {
    // Window increase = 1000 ms: discard the oldest row and append one row.
    memmove(ei_live_features,
            ei_live_features + 4,
            (EI_RAW_FEATURE_COUNT - 4) * sizeof(float));

    memcpy(ei_live_features + (EI_RAW_FEATURE_COUNT - 4),
           new_sample,
           sizeof(new_sample));
  }

#if EI_DATA_FORWARDER_MODE
  // COM7 -> Edge Impulse Data Forwarder.
  // EXACTLY 4 numeric values, no labels, no debug text.
  DFRawSerial.print(temperature, 2);
  DFRawSerial.print(",");
  DFRawSerial.print(current, 3);
  DFRawSerial.print(",");
  DFRawSerial.print(vibrationMagnitude, 2);
  DFRawSerial.print(",");
  DFRawSerial.println(rpm, 0);
#else
  // Local Serial Monitor mode: readable samples.
  Serial.print("EI model sample ");
  Serial.print(ei_sample_count);
  Serial.print("/5 | 10-sec acquisition row ");
  Serial.print(ei_acq_row_count);
  Serial.print("/10: T=");
  Serial.print(temperature, 2);
  Serial.print(" C=");
  Serial.print(current, 3);
  Serial.print(" A VIB=");
  Serial.print(vibrationMagnitude, 2);
  Serial.print(" RPM=");
  Serial.println(rpm, 0);

  if (ei_sample_count >= 5) {
    runEdgeImpulseInference();
  }
#endif
}


// ============================================================
// MOTOR VARIABLES
// ============================================================

bool motorCommand = false;

bool motorEnable = true;

bool manualMotorOff = false;

// No automatic restart after a fault.
bool faultAutoRestartPending = false;


// ============================================================
// PUSH BUTTON
// ============================================================

bool lastButtonState = HIGH;

unsigned long lastButtonPress = 0;

const unsigned long BUTTON_DEBOUNCE = 250;


// ============================================================
// STATUS
// ============================================================

String status = "STARTING";


// ============================================================
// AI / DIAGNOSIS
// ============================================================

float health = 100.0;

float rulHours = 2000.0;

float confidence = 95.0;

String faultPlace = "NONE";

String partName = "NONE";

String severity = "LOW";

String actionText = "MOTOR OK";

String ledStatus = "GREEN";


// ============================================================
// OLED PAGE
// ============================================================

int oledPage = 0;

unsigned long lastPageChange = 0;

const unsigned long OLED_PAGE_TIME = 5000;


// ============================================================
// TIMING
// ============================================================

unsigned long lastSensorTime = 0;

unsigned long lastOLEDTime = 0;

unsigned long lastBlynkTime = 0;

const unsigned long SENSOR_INTERVAL = 200;

const unsigned long OLED_INTERVAL = 300;

const unsigned long BLYNK_INTERVAL = 500;


// ============================================================
// CSV
// ============================================================

bool csvDataCollection = true;

// Dataset sampling starts when the motor is turned ON.
bool sampleRunActive = false;

unsigned long lastCSVTime = 0;

unsigned long csvSample = 0;

const unsigned long CSV_INTERVAL = 1000;


// ============================================================
// BLYNK TIMER
// ============================================================

BlynkTimer timer;


// ============================================================
// BLYNK LCD
// ============================================================

WidgetLCD blynkLCD(V15);


// ============================================================
// HALL INTERRUPT - NOISE FILTERED
// ============================================================

void IRAM_ATTR hallISR()
{
  // Ignore Hall pulses whenever the motor is commanded OFF.
  if (!motorCommand)
  {
    return;
  }

  uint32_t nowUs = micros();

  // Accept only pulses separated by at least 2 ms
  if (
    (uint32_t)(nowUs - lastHallPulseUs)
    >= HALL_MIN_PULSE_US
  )
  {
    pulseCount++;

    lastHallPulseUs = nowUs;
  }
}


// ============================================================
// BUILT-IN ESP32-S3 RGB LED
// ============================================================
// Uses the board variant's RGB_BUILTIN definition.
// rgbLedWrite() handles the onboard addressable GRB LED.

void setBuiltinRGB(uint8_t r, uint8_t g, uint8_t b)
{
#ifdef RGB_BUILTIN
  rgbLedWrite(RGB_BUILTIN, r, g, b);
#endif
}


// ============================================================
// LED CONTROL
// ============================================================

void setLEDs(
  bool green,
  bool yellow,
  bool red
)
{
  digitalWrite(GREEN_LED, green);
  digitalWrite(YELLOW_LED, yellow);
  digitalWrite(RED_LED, red);

  // Onboard ESP32-S3 RGB LED: NORMAL=green, WARNING=yellow, FAULT=red
  if (green)
    setBuiltinRGB(0, 255, 0);
  else if (yellow)
    setBuiltinRGB(255, 180, 0);
  else if (red)
    setBuiltinRGB(255, 0, 0);
  else
    setBuiltinRGB(0, 0, 0);
}


// ============================================================
// UPDATE LED STATUS
// ============================================================

void updateLEDStatus()
{
  if (status == "NORMAL")
  {
    setLEDs(true, false, false);

    ledStatus = "GREEN";
  }

  else if (status == "WARNING")
  {
    setLEDs(false, true, false);

    ledStatus = "YELLOW";
  }

  else
  {
    setLEDs(false, false, true);

    ledStatus = "RED";
  }
}


// ============================================================
// BUZZER OFF
// ============================================================

void buzzerOFF()
{
  digitalWrite(
    BUZZER_PIN,
    LOW
  );
}


// ============================================================
// BUZZER
// ============================================================

void updateBuzzer()
{
  static unsigned long lastBuzzerTime = 0;
  static bool buzzerState = false;

  unsigned long now = millis();

  // FAULT
  if (status == "FAULT")
  {
    digitalWrite(
      BUZZER_PIN,
      HIGH
    );

    return;
  }

  // WARNING
  if (status == "WARNING")
  {
    if (
      now - lastBuzzerTime >= 500
    )
    {
      lastBuzzerTime = now;

      buzzerState = !buzzerState;

      digitalWrite(
        BUZZER_PIN,
        buzzerState
      );
    }

    return;
  }

  // NORMAL
  buzzerState = false;

  digitalWrite(
    BUZZER_PIN,
    LOW
  );
}


// ============================================================
// BTS7960 STOP
// ============================================================

void stopBTS7960()
{
  ledcWrite(
    BTS_RPWM,
    0
  );

  ledcWrite(
    BTS_LPWM,
    0
  );

  digitalWrite(
    BTS_REN,
    LOW
  );

  digitalWrite(
    BTS_LEN,
    LOW
  );
}


// ============================================================
// BTS7960 FORWARD
// ============================================================

void startBTS7960()
{
  digitalWrite(
    BTS_REN,
    HIGH
  );

  digitalWrite(
    BTS_LEN,
    HIGH
  );

  ledcWrite(
    BTS_LPWM,
    0
  );

  ledcWrite(
    BTS_RPWM,
    MOTOR_SPEED
  );
}


// ============================================================
// MOTOR OFF
// ============================================================

void motorOFF()
{
  stopBTS7960();

  digitalWrite(
    RELAY_PIN,
    RELAY_OFF
  );

  motorCommand = false;

  // Stop this sample run. Next motor ON starts from sample 1.
  sampleRunActive = false;

  // Reset RPM measurement
  rpm = 0.0;

  rpmCheckEnabled = false;
  rpmLowFaultLatched = false;
  rpmHighFaultLatched = false;
  rpmZeroCount = 0;
  rpmCriticalCount = 0;
  rpmInvalidCount = 0;

  noInterrupts();

  pulseCount = 0;

  interrupts();
}


// ============================================================
// MOTOR ON
// Safety: a latched FAULT always blocks this function.
// ============================================================

void motorON()
{
  // SAFETY
  if (status == "FAULT")
  {
    motorOFF();

    DFSerial.println("FAULT ACTIVE");
    DFSerial.println("MOTOR BLOCKED");

    return;
  }

  digitalWrite(
    RELAY_PIN,
    RELAY_ON
  );

  delay(100);

  startBTS7960();

  motorCommand = true;

  // ----------------------------------------------------------
  // Restart RPM measurement
  // ----------------------------------------------------------

  noInterrupts();

  pulseCount = 0;

  lastHallPulseUs = micros();

  interrupts();

  motorStartTime = millis();
  lastRPMTime = motorStartTime;
  rpmCheckEnabled = true;

  // Start a fresh sample run for this motor ON cycle.
  sampleRunActive = true;
  resetEdgeImpulseBuffer();
  ei_last_sample_time = millis();
  csvSample = 0;
  lastCSVTime = millis();
  DFSerial.println("RPM MONITORING: IMMEDIATE");

  rpm = 0.0;

  // IMPORTANT:
  // Temperature/current/vibration are monitored immediately.
  // RPM fault evaluation starts after the configured startup window.
  rpmCheckEnabled = true;
  rpmLowFaultLatched = false;
  rpmHighFaultLatched = false;
  rpmZeroCount = 0;
  rpmCriticalCount = 0;
  rpmInvalidCount = 0;

  DFSerial.println("MOTOR ON");
  DFSerial.println("REAL-TIME SENSOR MONITORING ACTIVE");
  DFSerial.println("RPM MONITORING: 5 SEC STARTUP WINDOW");
}


// ============================================================
// PHYSICAL PUSH BUTTON
// ============================================================

void checkPushButton()
{
  bool buttonState =
    digitalRead(BUTTON_PIN);

  if (
    lastButtonState == HIGH &&
    buttonState == LOW &&
    millis() - lastButtonPress >
    BUTTON_DEBOUNCE
  )
  {
    lastButtonPress = millis();

    DFSerial.println();
    DFSerial.println("==============================");
    DFSerial.println("PHYSICAL BUTTON PRESSED");

    // ========================================================
    // FAULT
    // ========================================================

    if (status == "FAULT")
    {
      faultAutoRestartPending = false;
      // Re-evaluate the live sensors. If the fault is still present,
      // keep the motor blocked. If it has cleared, allow a fresh start.
      motorEnable = true;
      manualMotorOff = false;
      calculateStatus();

      if (status == "NORMAL" || status == "WARNING")
      {
        motorON();
        DFSerial.println("BUTTON -> FAULT CLEARED -> MOTOR ON");

        if (Blynk.connected())
          Blynk.virtualWrite(V0, 1);
      }
      else
      {
        motorEnable = false;
        manualMotorOff = true;
        motorOFF();
        DFSerial.println("FAULT STILL PRESENT -> MOTOR BLOCKED");
        if (Blynk.connected())
          Blynk.virtualWrite(V0, 0);
      }
    }

    // ========================================================
    // OFF -> ON
    // ========================================================

    else if (!motorCommand)
    {
      faultAutoRestartPending = false;
      motorEnable = true;

      manualMotorOff = false;

      motorON();

      DFSerial.println(
        "BUTTON -> MOTOR ON"
      );

      if (Blynk.connected())
      {
        Blynk.virtualWrite(
          V0,
          1
        );
      }
    }

    // ========================================================
    // ON -> OFF
    // ========================================================

    else
    {
      faultAutoRestartPending = false;
      manualMotorOff = true;

      motorOFF();

      DFSerial.println(
        "BUTTON -> MOTOR OFF"
      );

      if (Blynk.connected())
      {
        Blynk.virtualWrite(
          V0,
          0
        );
      }
    }

    DFSerial.println("==============================");
  }

  lastButtonState = buttonState;
}


// ============================================================
// BLYNK MOTOR BUTTON V0
// ============================================================

BLYNK_WRITE(V0)
{
  int value =
    param.asInt();

  DFSerial.print("BLYNK V0 = ");
  DFSerial.println(value);

  // ========================================================
  // BLYNK ON
  // ========================================================

  if (value == 1)
  {
    faultAutoRestartPending = false;
    motorEnable = true;
    manualMotorOff = false;

    if (status == "FAULT")
      calculateStatus();

    if (status == "NORMAL" || status == "WARNING")
    {
      motorON();
      DFSerial.println("BLYNK -> MOTOR ON");
    }
    else
    {
      motorEnable = false;
      manualMotorOff = true;
      motorOFF();
      DFSerial.println("FAULT -> MOTOR BLOCKED");
      Blynk.virtualWrite(V0, 0);
    }
  }

  // ========================================================
  // BLYNK OFF
  // ========================================================

  else
  {
    faultAutoRestartPending = false;
    motorEnable = false;

    manualMotorOff = true;

    motorOFF();

    DFSerial.println(
      "BLYNK -> MOTOR OFF"
    );
  }
}


// ============================================================
// ACS712 CURRENT - REPLACED / CORRECTED
// ============================================================

// The installed ACS712 configuration is being treated as the 5A
// version with 0.185 V/A sensitivity. Do not change this unless
// the physical ACS712 module is actually a different version.
#define CURRENT_ZERO_DEADBAND_ADC 5.0
#define CURRENT_MIN_DISPLAY       0.05
#define ACS712_5A_MAX_CURRENT     5.0

float readCurrent()
{
  // Motor OFF = no current measurement
  if (!motorCommand)
  {
    return 0.0;
  }

  uint32_t totalRaw = 0;

  for (int i = 0; i < CURRENT_SAMPLES; i++)
  {
    totalRaw += analogRead(CURRENT_PIN);
    delayMicroseconds(300);
  }

  float averageRaw =
      totalRaw / (float)CURRENT_SAMPLES;

  // Difference from calibrated ACS712 zero point
  float deltaRaw =
      averageRaw - (float)zeroADCraw;

  // Small ADC movement = zero/noise
  if (fabs(deltaRaw) <= CURRENT_ZERO_DEADBAND_ADC)
  {
    return 0.0;
  }

  // ESP32 ADC voltage
  const float ADC_REFERENCE_V = 3.30;

  float adcDifferenceV =
      (deltaRaw * ADC_REFERENCE_V) / 4095.0;

  // Remove the voltage-divider effect
  float acsDifferenceV =
      adcDifferenceV / DIVIDER_RATIO;

  // Convert ACS712 voltage difference to current
  float currentValue =
      fabs(acsDifferenceV / ACS712_SENSITIVITY);

  // Small calculated current = zero
  if (currentValue < CURRENT_MIN_DISPLAY)
  {
    currentValue = 0.0;
  }

  // Diagnostic information
  DFSerial.print("ACS RAW=");
  DFSerial.print(averageRaw, 1);

  DFSerial.print(" ZERO=");
  DFSerial.print(zeroADCraw, 1);

  DFSerial.print(" DELTA=");
  DFSerial.print(deltaRaw, 1);

  DFSerial.print(" CURRENT=");
  DFSerial.print(currentValue, 3);

  DFSerial.println(" A");

  if (currentValue > ACS712_5A_MAX_CURRENT)
  {
    DFSerial.println("WARNING: ACS712 5A RANGE EXCEEDED - CHECK WIRING/CALIBRATION");
  }

  return currentValue;
}


// ============================================================
// ACS712 CALIBRATION
// ============================================================

void calibrateACS712()
{
  DFSerial.println();
  DFSerial.println("================================");
  DFSerial.println("ACS712 ZERO CALIBRATION");
  DFSerial.println("MOTOR MUST BE DISCONNECTED");
  DFSerial.println("RELAY ON ZERO TEST");
  DFSerial.println("================================");

  // SAFETY: keep the motor power relay OFF during zero calibration.
  // The motor must be disconnected from the current path.
  stopBTS7960();
  digitalWrite(RELAY_PIN, RELAY_OFF);
  motorCommand = false;
  current = 0.0;

  delay(2000);

  uint64_t totalRaw = 0;
  const int calibrationSamples = 3000;

  for (int i = 0; i < calibrationSamples; i++)
  {
    totalRaw += analogRead(CURRENT_PIN);
    delayMicroseconds(500);
  }

  zeroADCraw = (uint16_t)(totalRaw / calibrationSamples);

  // Also report the corresponding ADC voltage for troubleshooting.
  zeroADCmV =
      (zeroADCraw * 3300.0) / 4095.0;

  digitalWrite(RELAY_PIN, RELAY_OFF);

  DFSerial.print("ACS712 zero RAW ADC = ");
  DFSerial.println(zeroADCraw);
  DFSerial.print("ACS712 zero ADC voltage = ");
  DFSerial.print(zeroADCmV, 1);
  DFSerial.println(" mV");
  DFSerial.println("Calibration complete.");
  DFSerial.println("Motor-disconnected current reference = 0.00 A");
  DFSerial.println("Relay kept OFF during calibration for safety.");
  DFSerial.println("================================");
}


// ============================================================
// TEMPERATURE
// ============================================================

void readTemperature()
{
  float t =
    temperatureSensor.getTempCByIndex(0);

  if (
    t == DEVICE_DISCONNECTED_C ||
    t < -100
  )
  {
    temperature = -127.0;
  }

  else
  {
    temperature = t;
  }

  temperatureSensor.requestTemperatures();
}


// ============================================================
// VIBRATION
// ============================================================

void readVibration()
{
  sensors_event_t event;

  accel.getEvent(&event);

  float x =
    event.acceleration.x;

  float y =
    event.acceleration.y;

  float z =
    event.acceleration.z;

  float totalAcceleration =
    sqrt(
      x * x +
      y * y +
      z * z
    );

  vibrationMagnitude =
    fabs(
      totalAcceleration - 9.81
    );

  if (vibrationMagnitude < 0.0)
  {
    vibrationMagnitude = 0.0;
  }
}


// ============================================================
// RPM - CORRECTED
// ============================================================

void readRPM()
{
  unsigned long now = millis();

  // Motor OFF: clear RPM state completely.
  if (!motorCommand)
  {
    rpm = 0.0;
    rpmCheckEnabled = false;
    rpmZeroCount = 0;
    rpmCriticalCount = 0;
    rpmInvalidCount = 0;
    rpmLowFaultLatched = false;
    rpmHighFaultLatched = false;

    noInterrupts();
    pulseCount = 0;
    interrupts();

    lastRPMTime = now;
    return;
  }

  unsigned long motorElapsed = now - motorStartTime;

  // First 5 seconds: measure/display RPM, but do not evaluate RPM faults.
  if (motorElapsed < RPM_STARTUP_WINDOW_MS)
  {
    rpmCheckEnabled = false;
    rpmZeroCount = 0;
    rpmCriticalCount = 0;
    rpmInvalidCount = 0;
    rpmLowFaultLatched = false;
    rpmHighFaultLatched = false;
  }
  else
  {
    rpmCheckEnabled = true;
  }

  // One-second RPM measurement window.
  if (now - lastRPMTime >= 1000)
  {
    unsigned long elapsed = now - lastRPMTime;
    lastRPMTime = now;

    noInterrupts();
    uint32_t pulses = pulseCount;
    pulseCount = 0;
    interrupts();

    float measuredRPM =
      (pulses * 60000.0) /
      ((float)elapsed * HALL_PULSES_PER_REV);

    rpm = measuredRPM;

    DFSerial.print("Hall pulses = ");
    DFSerial.print(pulses);
    DFSerial.print(" | RPM = ");
    DFSerial.println(measuredRPM, 0);

    if (!rpmCheckEnabled)
    {
      DFSerial.print("RPM STARTUP GRACE: ");
      DFSerial.print(motorElapsed / 1000);
      DFSerial.println(" / 5 sec");
      return;
    }

    // Above 6000 RPM is treated as high-RPM/overspeed fault.
    if (measuredRPM > RPM_NORMAL_MAX)
    {
      rpmInvalidCount++;
      rpmCriticalCount = 0;

      DFSerial.print("RPM HIGH: ");
      DFSerial.println(measuredRPM, 0);

      if (rpmInvalidCount >= RPM_INVALID_FAULT_COUNT)
      {
        rpmHighFaultLatched = true;
        DFSerial.println("RPM HIGH / OVERSPEED FAULT");
      }
      return;
    }

    rpmInvalidCount = 0;
    rpmHighFaultLatched = false;

    // Zero pulses while motor is commanded ON = stall/sensor fault.
    if (pulses == 0)
    {
      rpmZeroCount++;

      DFSerial.print("RPM ZERO COUNT = ");
      DFSerial.println(rpmZeroCount);

      if (rpmZeroCount >= RPM_ZERO_FAULT_COUNT)
      {
        rpmLowFaultLatched = true;
        DFSerial.println("RPM ZERO / STALL FAULT");
      }
    }
    else
    {
      rpmZeroCount = 0;
    }

    // 4500-6000 = NORMAL
    if (measuredRPM >= RPM_NORMAL_MIN &&
        measuredRPM <= RPM_NORMAL_MAX)
    {
      rpmCriticalCount = 0;
      rpmLowFaultLatched = false;
      DFSerial.println("RPM STATUS = NORMAL");
    }
    // 3000-4499 = WARNING
    else if (measuredRPM >= RPM_WARNING_MIN &&
             measuredRPM <= RPM_WARNING_MAX)
    {
      rpmCriticalCount = 0;
      rpmLowFaultLatched = false;
      DFSerial.println("RPM STATUS = WARNING");
    }
    // 0-2999 = CRITICAL / LOW RPM
    else if (measuredRPM <= RPM_CRITICAL_MAX)
    {
      rpmCriticalCount++;

      DFSerial.print("RPM CRITICAL COUNT = ");
      DFSerial.println(rpmCriticalCount);

      if (rpmCriticalCount >= RPM_CRITICAL_FAULT_COUNT)
      {
        rpmLowFaultLatched = true;
        DFSerial.println("RPM LOW / CRITICAL FAULT");
      }
    }
  }
}

// ============================================================
// RPM CRITICAL CHECK
// ============================================================

bool rpmCritical()
{
  if (!motorCommand || !rpmCheckEnabled)
    return false;

  // Fault is latched after the configured consecutive fault windows.
  return (rpmLowFaultLatched || rpmHighFaultLatched);
}


// ============================================================
// RPM WARNING CHECK
// ============================================================

bool rpmWarning()
{
  if (!motorCommand || !rpmCheckEnabled)
    return false;

  return (
    rpm >= RPM_WARNING_MIN &&
    rpm <= RPM_WARNING_MAX
  );
}

// ============================================================
// CALCULATE HEALTH + RUL + DIAGNOSIS
// ============================================================

void calculateDisplayInformation()
{
  float score = 100.0;


  // ==========================================================
  // TEMPERATURE PENALTY
  // ==========================================================

  if (
    temperature > TEMP_NORMAL_MAX &&
    temperature < TEMP_FAULT_MIN
  )
  {
    float penalty =
      (
        (temperature - TEMP_NORMAL_MAX) /
        (TEMP_FAULT_MIN - TEMP_NORMAL_MAX)
      ) * 25.0;

    score -= penalty;
  }

  else if (
    temperature >= TEMP_FAULT_MIN
  )
  {
    score -= 45.0;
  }


  // ==========================================================
  // CURRENT PENALTY
  // ==========================================================

  if (
    current >= CURRENT_NORMAL_MAX &&
    current < CURRENT_FAULT_MIN
  )
  {
    float penalty =
      (
        (current - CURRENT_NORMAL_MAX) /
        (CURRENT_FAULT_MIN - CURRENT_NORMAL_MAX)
      ) * 25.0;

    score -= penalty;
  }

  else if (
    current >= CURRENT_FAULT_MIN
  )
  {
    score -= 45.0;
  }


  // ==========================================================
  // VIBRATION PENALTY
  // ==========================================================

  if (
    vibrationMagnitude >= VIB_NORMAL_MAX &&
    vibrationMagnitude < VIB_FAULT_MIN
  )
  {
    float penalty =
      (
        (vibrationMagnitude - VIB_NORMAL_MAX) /
        (VIB_FAULT_MIN - VIB_NORMAL_MAX)
      ) * 25.0;

    score -= penalty;
  }

  else if (
    vibrationMagnitude >= VIB_FAULT_MIN
  )
  {
    score -= 45.0;
  }


  // ==========================================================
  // RPM PENALTY
  // ==========================================================

  if (
    motorCommand &&
    rpmCheckEnabled
  )
  {
    // 4500-6000 RPM = normal
    if (rpm >= RPM_NORMAL_MIN && rpm <= RPM_NORMAL_MAX)
    {
      // no RPM penalty
    }
    // 3000-4499 RPM = warning
    else if (rpm >= RPM_WARNING_MIN && rpm <= RPM_WARNING_MAX)
    {
      score -= 20.0;
    }
    // 0-2999 RPM or >6000 RPM = critical
    else
    {
      score -= 40.0;
    }
  }


  // ==========================================================
  // LIMIT HEALTH
  // ==========================================================

  if (score > 100.0)
  {
    score = 100.0;
  }

  if (score < 0.0)
  {
    score = 0.0;
  }

  health = score;


  // ==========================================================
  // RUL (MAXIMUM = 2000 HOURS)
  // Health 100% -> 2000 h; 50% -> 1000 h; 0% -> 0 h
  // ==========================================================
// RUL DISTRIBUTION:
// NORMAL health 100% -> 2000 h maximum
// WARNING health 50-99% -> 1000-1980 h (health dependent)
// CRITICAL health 0-49% -> 0-980 h (health dependent)

  rulHours =
    health * 20.0;


  // ==========================================================
  // DEFAULT DIAGNOSIS
  // ==========================================================

  faultPlace = "NONE";

  partName = "NONE";

  severity = "LOW";

  actionText = "MOTOR OK";

  confidence = 95.0;


  // ==========================================================
  // SENSOR ERROR
  // ==========================================================

  if (
    temperature < -50
  )
  {
    faultPlace = "TEMP SENSOR";
    partName = "DS18B20";
    severity = "HIGH";
    actionText = "CHECK SENSOR";
    confidence = 99.0;
  }


  // ==========================================================
  // OVERHEAT
  // ==========================================================

  else if (
    temperature >= TEMP_FAULT_MIN
  )
  {
    faultPlace = "OVERHEAT";
    partName = "MOTOR";
    severity = "HIGH";
    actionText = "STOP & COOL";
    confidence = 98.0;
  }


  // ==========================================================
  // OVERCURRENT
  // ==========================================================

  else if (
    current >= CURRENT_FAULT_MIN
  )
  {
    faultPlace = "OVERCURRENT";
    partName = "WINDING";
    severity = "HIGH";
    actionText = "CHECK WINDING";
    confidence = 97.0;
  }


  // ==========================================================
  // HIGH VIBRATION
  // ==========================================================

  else if (
    vibrationMagnitude >= VIB_FAULT_MIN
  )
  {
    faultPlace = "HIGH VIB";
    partName = "BEARING";
    severity = "HIGH";
    actionText = "CHECK BEARING";
    confidence = 94.0;
  }


  // ==========================================================
  // STALL / NO RPM / LOW RPM CRITICAL
  // ==========================================================

  else if (
    motorCommand &&
    rpmCheckEnabled &&
    rpmLowFaultLatched
  )
  {
    faultPlace = "STALL/JAM";
    partName = "ROTOR";
    severity = "HIGH";
    actionText = "STOP & CHECK";
    confidence = 96.0;
  }


  // ==========================================================
  // CRITICAL HIGH RPM / INVALID HIGH RPM
  // ==========================================================

  else if (
    motorCommand &&
    rpmCheckEnabled &&
    rpmHighFaultLatched
  )
  {
    faultPlace = "HIGH RPM";
    partName = "SHAFT / HALL";
    severity = "HIGH";
    actionText = "STOP & CHECK SENSOR";
    confidence = 95.0;
  }

  // ==========================================================
  // HIGH TEMPERATURE WARNING
  // ==========================================================

  else if (
    temperature > TEMP_NORMAL_MAX &&
    temperature < TEMP_FAULT_MIN
  )
  {
    faultPlace = "HIGH TEMP";
    partName = "MOTOR";
    severity = "MEDIUM";
    actionText = "MONITOR TEMP";
    confidence = 91.0;
  }


  // ==========================================================
  // CURRENT WARNING
  // ==========================================================

  else if (
    current >= CURRENT_NORMAL_MAX &&
    current < CURRENT_FAULT_MIN
  )
  {
    faultPlace = "OVERLOAD";
    partName = "WINDING";
    severity = "MEDIUM";
    actionText = "REDUCE LOAD";
    confidence = 90.0;
  }


  // ==========================================================
  // VIBRATION WARNING
  // ==========================================================

  else if (
    vibrationMagnitude >= VIB_NORMAL_MAX &&
    vibrationMagnitude < VIB_FAULT_MIN
  )
  {
    faultPlace = "BEARING WEAR";
    partName = "BEARING";
    severity = "MEDIUM";
    actionText = "CHECK BEARING";
    confidence = 92.0;
  }


  // ==========================================================
  // RPM WARNING: 3000-4499
  // ==========================================================

  else if (
    motorCommand &&
    rpmCheckEnabled &&
    rpm >= RPM_WARNING_MIN &&
    rpm <= RPM_WARNING_MAX
  )
  {
    faultPlace = "LOW RPM";
    partName = "MOTOR SPEED";
    severity = "MEDIUM";
    actionText = "CHECK LOAD";
    confidence = 91.0;
  }


  // ==========================================================
  // RPM CRITICAL: 0-2999
  // ==========================================================

  else if (
    motorCommand &&
    rpmCheckEnabled &&
    rpmLowFaultLatched
  )
  {
    faultPlace = "LOW RPM";
    partName = "MOTOR / LOAD";
    severity = "HIGH";
    actionText = "STOP MOTOR";
    confidence = 95.0;
  }


  // ==========================================================
  // HIGH RPM: >6000
  // ==========================================================

  else if (
    motorCommand &&
    rpmCheckEnabled &&
    rpmHighFaultLatched
  )
  {
    faultPlace = "HIGH RPM";
    partName = "SHAFT / HALL";
    severity = "HIGH";
    actionText = "STOP MOTOR";
    confidence = 95.0;
  }


  // ==========================================================
  // NORMAL
  // ==========================================================

  if (
    status == "NORMAL" &&
    faultPlace == "NONE"
  )
  {
    faultPlace = "NONE";
    partName = "NONE";
    severity = "LOW";
    actionText = "MOTOR OK";
    confidence = 95.0;
  }


  // ==========================================================
  // WARNING DEFAULT
  // ==========================================================

  else if (
    status == "WARNING"
  )
  {
    if (
      faultPlace == "NONE"
    )
    {
      faultPlace = "MONITOR";
      partName = "MOTOR";
      severity = "MEDIUM";
      actionText = "MONITOR";
      confidence = 85.0;
    }
  }


  // ==========================================================
  // FAULT DEFAULT
  // ==========================================================

  else if (
    status == "FAULT"
  )
  {
    if (
      faultPlace == "NONE"
    )
    {
      faultPlace = "SYSTEM";
      partName = "MOTOR";
      severity = "HIGH";
      actionText = "STOP & CHECK";
      confidence = 90.0;
    }
  }
}


// ============================================================
// STATUS LOGIC
// ============================================================

void calculateStatus()
{
  String previousStatus = status;

  // ==========================================================
  // SENSOR ERROR
  // ==========================================================
  if (temperature < -50)
  {
    status = "FAULT";
  }

  // ==========================================================
  // CRITICAL / FAULT
  // ==========================================================
  else if (
    temperature >= TEMP_FAULT_MIN ||
    current >= CURRENT_FAULT_MIN ||
    vibrationMagnitude >= VIB_FAULT_MIN ||
    rpmCritical()
  )
  {
    status = "FAULT";
  }

  // ==========================================================
  // NORMAL
  // ==========================================================
  else if (
    temperature <= TEMP_NORMAL_MAX &&
    current < CURRENT_NORMAL_MAX &&
    vibrationMagnitude < VIB_NORMAL_MAX &&
    !rpmWarning()
  )
  {
    status = "NORMAL";
  }

  // ==========================================================
  // WARNING
  // ==========================================================
  else
  {
    status = "WARNING";
  }

  // Update AI/diagnosis information after status is known.
  calculateDisplayInformation();
  updateLEDStatus();

  // ==========================================================
  // FAULT -> MOTOR OFF
  // ==========================================================
  if (status == "FAULT")
  {
    // Latch the motor OFF after any critical fault. It must not
    // restart automatically when the readings return to NORMAL/WARNING.
    motorEnable = false;
    manualMotorOff = true;
    faultAutoRestartPending = false;

    if (motorCommand)
    {
      DFSerial.println();
      DFSerial.println("================================");
      DFSerial.println("CRITICAL / FAULT DETECTED");

      DFSerial.print("TEMPERATURE = ");
      DFSerial.print(temperature, 1);
      DFSerial.println(" C");

      DFSerial.print("CURRENT = ");
      DFSerial.print(current, 2);
      DFSerial.println(" A");

      DFSerial.print("VIBRATION = ");
      DFSerial.println(vibrationMagnitude, 2);

      DFSerial.print("RPM = ");
      DFSerial.println(rpm, 0);

      DFSerial.print("FAULT = ");
      DFSerial.println(faultPlace);

      DFSerial.print("PART = ");
      DFSerial.println(partName);

      DFSerial.print("ACTION = ");
      DFSerial.println(actionText);

      DFSerial.println("MOTOR OFF");
      DFSerial.println("================================");

      motorOFF();

      // Fault stops the motor. There is NO automatic restart.
      // The user must press the button or use Blynk to start it again.
    }
    else
    {
      stopBTS7960();
      digitalWrite(RELAY_PIN, RELAY_OFF);
    }

    return;
  }

  // ==========================================================
  // AUTOMATIC MOTOR RUN: NORMAL / WARNING
  // ==========================================================
  // Run continuously in NORMAL or WARNING when enabled by the
  // user/startup state. A manual OFF command remains respected.
  // FAULT is handled above and always stops the motor.
  if ((status == "NORMAL" || status == "WARNING") &&
      motorEnable && !manualMotorOff && !motorCommand)
  {
    DFSerial.println("NORMAL/WARNING -> AUTOMATIC MOTOR START");
    motorON();
  }

  // ==========================================================
  // STATUS CHANGE
  // ==========================================================
  if (previousStatus != status)
  {
    DFSerial.println();
    DFSerial.println("==============================");

    DFSerial.print("STATUS: ");
    DFSerial.print(previousStatus);
    DFSerial.print(" -> ");
    DFSerial.println(status);

    DFSerial.print("TEMPERATURE: ");
    DFSerial.print(temperature, 1);
    DFSerial.println(" C");

    DFSerial.print("CURRENT: ");
    DFSerial.print(current, 2);
    DFSerial.println(" A");

    DFSerial.print("VIBRATION: ");
    DFSerial.println(vibrationMagnitude, 2);

    DFSerial.print("RPM: ");
    DFSerial.println(rpm, 0);

    DFSerial.print("FAULT: ");
    DFSerial.println(faultPlace);

    DFSerial.print("PART: ");
    DFSerial.println(partName);

    DFSerial.print("ACTION: ");
    DFSerial.println(actionText);

    DFSerial.println("==============================");
  }

  // ==========================================================
  // MOTOR CONTROL WORKFLOW
  // ==========================================================
  // NORMAL/WARNING status does NOT automatically start the motor.
  // Motor ON/OFF is controlled only by the physical push button
  // or Blynk V0. A genuine FAULT can still stop the motor.
}

// ============================================================
// OLED PAGE 1
// ============================================================

void showOLEDPage1()
{
  display.clearDisplay();

  display.setTextSize(1);

  display.setTextColor(
    SH110X_WHITE
  );

  display.setCursor(0, 0);

  display.println(
    "EDGE AI MONITOR"
  );

  display.setCursor(0, 11);

  display.print("STATUS: ");
  display.println(status);

  display.setCursor(0, 22);

  display.print("TEMP: ");
  display.print(temperature, 1);
  display.println(" C");

  display.setCursor(0, 33);

  display.print("CURR: ");
  display.print(current, 2);
  display.println(" A");

  display.setCursor(0, 44);

  display.print("VIB: ");
  display.print(vibrationMagnitude, 1);

  display.setCursor(72, 44);

  display.print("RPM:");
  display.print(rpm, 0);

  display.setCursor(0, 55);

  display.print(
    motorCommand
    ? "MOTOR:ON"
    : "MOTOR:OFF"
  );

  display.display();
}


// ============================================================
// OLED PAGE 2
// ============================================================

void showOLEDPage2()
{
  display.clearDisplay();

  display.setTextSize(1);

  display.setTextColor(
    SH110X_WHITE
  );

  display.setCursor(0, 0);

  display.println(
    "AI HEALTH"
  );

  display.setCursor(0, 12);

  display.print("HEALTH: ");
  display.print(health, 0);
  display.println("%");

  display.setCursor(0, 24);

  display.print("RUL: ");
  display.print(rulHours, 0);
  display.println(" H");

  display.setCursor(0, 36);

  display.print("MODE: ");

  if (
    WiFi.status() == WL_CONNECTED
  )
  {
    display.println("ONLINE");
  }

  else
  {
    display.println("OFFLINE");
  }

  display.setCursor(0, 48);

  display.print("MOTOR: ");

  display.println(
    motorCommand
    ? "ON"
    : "OFF"
  );

  display.setCursor(0, 59);

  display.print("LED: ");
  display.print(ledStatus);

  display.display();
}


// ============================================================
// OLED PAGE 3
// ============================================================

void showOLEDPage3()
{
  display.clearDisplay();

  display.setTextSize(1);

  display.setTextColor(
    SH110X_WHITE
  );

  display.setCursor(0, 0);

  display.println(
    "AI DIAGNOSIS"
  );

  display.setCursor(0, 11);

  display.print("FAULT:");
  display.println(faultPlace);

  display.setCursor(0, 22);

  display.print("PART:");
  display.println(partName);

  display.setCursor(0, 33);

  display.print("SEV:");
  display.print(severity);

  display.setCursor(75, 33);

  display.print("C:");
  display.print(confidence, 0);
  display.print("%");

  display.setCursor(0, 45);

  display.print("ACT:");
  display.println(actionText);

  display.setCursor(0, 57);

  display.print("MODE:");

  if (
    WiFi.status() == WL_CONNECTED
  )
  {
    display.print("ONLINE");
  }

  else
  {
    display.print("OFFLINE");
  }

  display.display();
}


// ============================================================
// OLED UPDATE
// ============================================================

void updateOLED()
{
  unsigned long now =
    millis();

  if (
    now - lastPageChange >=
    OLED_PAGE_TIME
  )
  {
    lastPageChange = now;

    oledPage++;

    if (
      oledPage > 2
    )
    {
      oledPage = 0;
    }
  }

  if (
    oledPage == 0
  )
  {
    showOLEDPage1();
  }

  else if (
    oledPage == 1
  )
  {
    showOLEDPage2();
  }

  else
  {
    showOLEDPage3();
  }
}


// ============================================================
// BLYNK LCD V15
// ============================================================

void updateBlynkLCD()
{
  if (
    !Blynk.connected()
  )
  {
    return;
  }

  blynkLCD.clear();

  if (
    status == "NORMAL"
  )
  {
    blynkLCD.print(
      0,
      0,
      "GREEN NORMAL"
    );
  }

  else if (
    status == "WARNING"
  )
  {
    blynkLCD.print(
      0,
      0,
      "YELLOW WARNING"
    );
  }

  else
  {
    blynkLCD.print(
      0,
      0,
      "RED CRITICAL"
    );
  }

  blynkLCD.print(
    0,
    1,
    "T:" +
    String(temperature, 1) +
    " I:" +
    String(current, 1)
  );

  blynkLCD.print(
    0,
    2,
    "V:" +
    String(vibrationMagnitude, 1) +
    " R:" +
    String(rpm, 0)
  );

  blynkLCD.print(
    0,
    3,
    "M:" +
    String(
      motorCommand
      ? "ON"
      : "OFF"
    ) +
    " H:" +
    String(
      health,
      0
    ) +
    "%"
  );
}


// ============================================================
// SEND DATA TO BLYNK
// ============================================================

void sendDataToBlynk()
{
  if (
    !Blynk.connected()
  )
  {
    return;
  }

  Blynk.virtualWrite(
    V1,
    status
  );

  Blynk.virtualWrite(
    V2,
    temperature
  );

  Blynk.virtualWrite(
    V3,
    current
  );

  Blynk.virtualWrite(
    V4,
    rpm
  );

  Blynk.virtualWrite(
    V5,
    vibrationMagnitude
  );

  Blynk.virtualWrite(
    V6,
    motorCommand ? 1 : 0
  );

  Blynk.virtualWrite(
    V7,
    health
  );

  Blynk.virtualWrite(
    V8,
    rulHours
  );

  Blynk.virtualWrite(
    V9,
    faultPlace
  );

  Blynk.virtualWrite(
    V10,
    severity
  );

  Blynk.virtualWrite(
    V11,
    confidence
  );

  Blynk.virtualWrite(
    V12,
    actionText
  );

  Blynk.virtualWrite(
    V13,
    ledStatus
  );

  String modeText =
    WiFi.status() == WL_CONNECTED
    ? "ONLINE"
    : "OFFLINE";

  Blynk.virtualWrite(
    V14,
    modeText
  );

  Blynk.virtualWrite(
    V16,
    partName
  );

  updateBlynkLCD();
}


// ============================================================
// CSV DATA - 15 PARAMETERS
// ============================================================

void printCSVData()
{
  if (
    !csvDataCollection ||
    !sampleRunActive ||
    !motorCommand
  )
  {
    return;
  }

  unsigned long now =
    millis();

  if (
    now - lastCSVTime <
    CSV_INTERVAL
  )
  {
    return;
  }

  lastCSVTime = now;

  // Do not save invalid temperature
  if (
    temperature < -50
  )
  {
    return;
  }

  csvSample++;


  // ==========================================================
  // SAMPLE
  // ==========================================================

  DFSerial.print(
    csvSample
  );

  DFSerial.print(",");


  // ==========================================================
  // TIME
  // ==========================================================

  DFSerial.print(
    now / 1000.0,
    1
  );

  DFSerial.print(",");


  // ==========================================================
  // TEMPERATURE
  // ==========================================================

  DFSerial.print(
    temperature,
    2
  );

  DFSerial.print(",");


  // ==========================================================
  // CURRENT
  // ==========================================================

  DFSerial.print(
    current,
    3
  );

  DFSerial.print(",");


  // ==========================================================
  // VIBRATION
  // ==========================================================

  DFSerial.print(
    vibrationMagnitude,
    2
  );

  DFSerial.print(",");


  // ==========================================================
  // RPM
  // ==========================================================

  DFSerial.print(
    rpm,
    0
  );

  DFSerial.print(",");


  // ==========================================================
  // MOTOR STATE
  // ==========================================================

  DFSerial.print(
    motorCommand
    ? "ON"
    : "OFF"
  );

  DFSerial.print(",");


  // ==========================================================
  // MODE
  // ==========================================================

  if (
    WiFi.status() ==
    WL_CONNECTED
  )
  {
    DFSerial.print(
      "ONLINE"
    );
  }

  else
  {
    DFSerial.print(
      "OFFLINE"
    );
  }

  DFSerial.print(",");


  // ==========================================================
  // STATUS
  // ==========================================================

  DFSerial.print(
    status
  );

  DFSerial.print(",");


  // ==========================================================
  // HEALTH
  // ==========================================================

  DFSerial.print(
    health,
    0
  );

  DFSerial.print(",");


  // ==========================================================
  // RUL (MAXIMUM = 2000 HOURS)
  // Health 100% -> 2000 h; 50% -> 1000 h; 0% -> 0 h
  // ==========================================================

  DFSerial.print(
    rulHours,
    0
  );

  DFSerial.print(",");


  // ==========================================================
  // FAULT
  // ==========================================================

  DFSerial.print(
    faultPlace
  );

  DFSerial.print(",");


  // ==========================================================
  // FAULT PART
  // ==========================================================

  DFSerial.print(
    partName
  );

  DFSerial.print(",");


  // ==========================================================
  // SEVERITY
  // ==========================================================

  DFSerial.print(
    severity
  );

  DFSerial.print(",");


  // ==========================================================
  // ACTION
  // ==========================================================

  DFSerial.println(
    actionText
  );
}


// ============================================================
// READ ALL SENSORS
// ============================================================

void readSensors()
{
  unsigned long now =
    millis();


  // ==========================================================
  // SENSOR READING
  // ==========================================================

  if (
    now - lastSensorTime >=
    SENSOR_INTERVAL
  )
  {
    lastSensorTime = now;

    readTemperature();

    current =
      readCurrent();

    readVibration();

    readRPM();

    calculateStatus();

    // Edge Impulse: collect one 1 Hz sample into the rolling 5-second window.
    collectEdgeImpulseSample();
  }


  // ==========================================================
  // OLED
  // ==========================================================

  if (
    now - lastOLEDTime >=
    OLED_INTERVAL
  )
  {
    lastOLEDTime = now;

    updateOLED();
  }


  // ==========================================================
  // BLYNK
  // ==========================================================

  if (
    now - lastBlynkTime >=
    BLYNK_INTERVAL
  )
  {
    lastBlynkTime = now;

    sendDataToBlynk();
  }


  // ==========================================================
  // CSV
  // ==========================================================

  // Disabled while using Edge Impulse Data Forwarder.
  // printCSVData();
}


// ============================================================
// SETUP
// ============================================================

void setup()
{
  Serial.begin(115200);
  delay(500);

#if EI_DATA_FORWARDER_MODE
  // Data Forwarder mode: COM7 is reserved for numeric CSV data.
#else
  Serial.println("\n=== LOCAL EDGE IMPULSE INFERENCE MODE ===");
  Serial.println("Serial Monitor output enabled.");
#endif

  DFSerial.begin(115200);

  delay(200);

  DFSerial.print("Edge Impulse expected frame size: ");
  DFSerial.println(EI_CLASSIFIER_DSP_INPUT_FRAME_SIZE);
  DFSerial.println("Live input: 4 axes, 1 Hz, 5-second window, 1-second stride");

  DFSerial.println();
  DFSerial.println(
    "================================"
  );

  DFSerial.println(
    "ESP32-S3 EDGE AI MONITOR"
  );

  DFSerial.println(
    "PREDICTIVE MAINTENANCE"
  );

  DFSerial.println(
    "RPM 4500-6000 NORMAL / 3000-4499 WARNING / 0-2999 CRITICAL / >6000 OVERSPEED"
  );

  DFSerial.println(
    "================================"
  );

  DFSerial.println(
    "CSV: Sample,Time_s,Temperature_C,Current_A,Vibration,RPM,Motor_State,Mode,Status,Health,RUL_h,Fault,Fault_Part,Severity,Action"
  );


  // ==========================================================
  // LEDS
  // ==========================================================

  pinMode(
    GREEN_LED,
    OUTPUT
  );

  pinMode(
    YELLOW_LED,
    OUTPUT
  );

  pinMode(
    RED_LED,
    OUTPUT
  );

  setLEDs(
    false,
    false,
    false
  );


  // ==========================================================
  // BUTTON
  // ==========================================================

  pinMode(
    BUTTON_PIN,
    INPUT_PULLUP
  );


  // ==========================================================
  // BUZZER
  // ==========================================================

  pinMode(
    BUZZER_PIN,
    OUTPUT
  );

  buzzerOFF();


  // ==========================================================
  // RELAY
  // ==========================================================

  pinMode(
    RELAY_PIN,
    OUTPUT
  );

  digitalWrite(
    RELAY_PIN,
    RELAY_OFF
  );


  // ==========================================================
  // BTS7960
  // ==========================================================

  pinMode(
    BTS_REN,
    OUTPUT
  );

  pinMode(
    BTS_LEN,
    OUTPUT
  );

  digitalWrite(
    BTS_REN,
    LOW
  );

  digitalWrite(
    BTS_LEN,
    LOW
  );

  ledcAttach(
    BTS_RPWM,
    PWM_FREQ,
    PWM_RES
  );

  ledcAttach(
    BTS_LPWM,
    PWM_FREQ,
    PWM_RES
  );

  ledcWrite(
    BTS_RPWM,
    0
  );

  ledcWrite(
    BTS_LPWM,
    0
  );


  // ==========================================================
  // I2C
  // ==========================================================

  Wire.begin(
    SDA_PIN,
    SCL_PIN
  );


  // ==========================================================
  // OLED
  // ==========================================================

  if (
    !display.begin(
      OLED_ADDRESS,
      true
    )
  )
  {
    DFSerial.println(
      "OLED NOT FOUND"
    );
  }

  else
  {
    DFSerial.println(
      "OLED OK"
    );

    display.clearDisplay();

    display.setTextColor(
      SH110X_WHITE
    );

    display.setTextSize(1);

    display.setCursor(
      0,
      0
    );

    display.println(
      "EDGE AI MONITOR"
    );

    display.setCursor(
      0,
      20
    );

    display.println(
      "ESP32-S3"
    );

    display.setCursor(
      0,
      40
    );

    display.println(
      "Starting..."
    );

    display.display();

    delay(500);
  }


  // ==========================================================
  // ADXL345
  // ==========================================================

  if (
    !accel.begin()
  )
  {
    DFSerial.println(
      "ADXL345 NOT FOUND"
    );

    setLEDs(
      false,
      false,
      true
    );
  }

  else
  {
    DFSerial.println(
      "ADXL345 OK"
    );

    accel.setRange(
      ADXL345_RANGE_16_G
    );
  }


  // ==========================================================
  // DS18B20
  // ==========================================================

  temperatureSensor.begin();

  temperatureSensor.setResolution(
    9
  );

  temperatureSensor.setWaitForConversion(
    false
  );

  temperatureSensor.requestTemperatures();


  // ==========================================================
  // HALL SENSOR
  // ==========================================================

  pinMode(
    HALL_PIN,
    INPUT_PULLUP
  );

  // Initialize Hall timing
  lastHallPulseUs = micros();

  attachInterrupt(
    digitalPinToInterrupt(HALL_PIN),
    hallISR,
    FALLING
  );


  // ==========================================================
  // ACS712
  // ==========================================================

  analogReadResolution(
    12
  );

  analogSetPinAttenuation(
    CURRENT_PIN,
    ADC_11db
  );


  // ==========================================================
  // ACS CALIBRATION
  // ==========================================================

  calibrateACS712();


  // ==========================================================
  // WIFI
  // ==========================================================

  DFSerial.println(
    "Connecting WiFi..."
  );

  WiFi.mode(
    WIFI_STA
  );

  WiFi.begin(
    ssid,
    pass
  );

  unsigned long wifiStart =
    millis();

  while (
    WiFi.status() != WL_CONNECTED &&
    millis() - wifiStart < 15000
  )
  {
    delay(100);

    DFSerial.print(".");
  }

  DFSerial.println();


  // ==========================================================
  // BLYNK
  // ==========================================================

  // IMPORTANT:
  // Replace BLYNK_AUTH_TOKEN above with the exact Auth Token
  // from the Blynk device. "Invalid auth token" is not a GPIO
  // or sensor problem.

  if (
    WiFi.status() == WL_CONNECTED
  )
  {
    DFSerial.println(
      "WiFi CONNECTED"
    );

    DFSerial.print(
      "IP: "
    );

    DFSerial.println(
      WiFi.localIP()
    );

    Blynk.config(
      BLYNK_AUTH_TOKEN
    );

    if (
      Blynk.connect(5000)
    )
    {
      DFSerial.println(
        "BLYNK CONNECTED"
      );
    }

    else
    {
      DFSerial.println(
        "BLYNK CONNECTION FAILED"
      );
    }
  }

  else
  {
    DFSerial.println(
      "WIFI FAILED"
    );

    DFSerial.println(
      "OFFLINE MODE ACTIVE"
    );
  }


  // ==========================================================
  // INITIAL STATE
  // ==========================================================

  status =
    "NORMAL";

  motorEnable =
    true;

  motorCommand =
    false;

  manualMotorOff =
    false;

  faultAutoRestartPending =
    false;

  current =
    0.0;

  rpm =
    0.0;

  sampleRunActive =
    false;

  csvSample =
    0;

  rpmCheckEnabled =
    false;

  health =
    100.0;

  rulHours =
    2000.0;

  confidence =
    95.0;

  faultPlace =
    "NONE";

  partName =
    "NONE";

  severity =
    "LOW";

  actionText =
    "MOTOR OK";

  ledStatus =
    "GREEN";


  // ==========================================================
  // MOTOR STARTS OFF
  // ==========================================================

  motorOFF();

  setLEDs(
    true,
    false,
    false
  );

  buzzerOFF();


  // ==========================================================
  // TIMER
  // ==========================================================

  timer.setInterval(
    50L,
    readSensors
  );

  lastRPMTime =
    millis();

  lastSensorTime =
    millis();

  lastOLEDTime =
    millis();

  lastBlynkTime =
    millis();

  lastCSVTime =
    millis();

  lastPageChange =
    millis();


  // ==========================================================
  // CSV HEADER
  // ==========================================================

  DFSerial.println();

  DFSerial.println(
    "Sample,Time_s,Temperature_C,Current_A,Vibration,RPM,Motor_State,Mode,Status,Health_pct,RUL_Hours,Fault,Fault_Part,Severity,Action"
  );


  // ==========================================================
  // BLYNK LCD
  // ==========================================================

  if (
    Blynk.connected()
  )
  {
    updateBlynkLCD();
  }


  // ==========================================================
  // READY
  // ==========================================================

  DFSerial.println();

  DFSerial.println(
    "================================"
  );

  DFSerial.println(
    "SYSTEM READY"
  );

  DFSerial.println(
    "================================"
  );

  DFSerial.println(
    "TEMP <=33 C     = NORMAL"
  );

  DFSerial.println(
    "TEMP >33-<37 C  = WARNING"
  );

  DFSerial.println(
    "TEMP >=37 C     = CRITICAL"
  );

  DFSerial.println(
    "CURRENT <2.5 A  = NORMAL"
  );

  DFSerial.println(
    "CURRENT 2.5-<4 A= WARNING"
  );

  DFSerial.println(
    "CURRENT >=4 A   = CRITICAL"
  );

  DFSerial.println(
    "VIB <12         = NORMAL"
  );

  DFSerial.println(
    "VIB 12-<20      = WARNING"
  );

  DFSerial.println(
    "VIB >=20        = CRITICAL"
  );

  DFSerial.println(
    "RPM 4500-6000    = NORMAL"
  );

  DFSerial.println(
    "RPM 3000-4499    = WARNING"
  );

  DFSerial.println(
    "RPM 0-2999       = CRITICAL"
  );

  DFSerial.println(
    "RPM >6000        = OVERSPEED / SENSOR FAULT"
  );

  DFSerial.println(
    "RPM MONITORING  = AFTER 5 SEC STARTUP GRACE"
  );

  DFSerial.println(
    "RPM STARTUP GRACE = 5 SEC"
  );

  DFSerial.println(
    "RPM FILTER      = 2 ms"
  );

  DFSerial.println(
    "NORMAL  = MOTOR ON"
  );

  DFSerial.println(
    "WARNING = MOTOR ON"
  );

  DFSerial.println(
    "FAULT   = MOTOR OFF"
  );

  DFSerial.println(
    "GREEN   = NORMAL"
  );

  DFSerial.println(
    "YELLOW  = WARNING"
  );

  DFSerial.println(
    "RED     = CRITICAL"
  );

  DFSerial.println(
    "CSV = 1 SAMPLE / SECOND WHEN MOTOR ON"
  );

  DFSerial.println(
    "================================"
  );
}


// ============================================================
// MAIN LOOP
// ============================================================

void loop()
{
  // ==========================================================
  // BLYNK
  // ==========================================================

  if (
    WiFi.status() == WL_CONNECTED
  )
  {
    Blynk.run();
  }


  // ==========================================================
  // TIMER
  // ==========================================================

  timer.run();


  // ==========================================================
  // PHYSICAL BUTTON
  // ==========================================================

  checkPushButton();


  // ==========================================================
  // BUZZER
  // ==========================================================

  updateBuzzer();


  // ==========================================================
  // BLYNK RECONNECT
  // ==========================================================

  static unsigned long lastBlynkReconnect = 0;

  if (WiFi.status() == WL_CONNECTED && !Blynk.connected())
  {
    if (millis() - lastBlynkReconnect >= 5000)
    {
      lastBlynkReconnect = millis();
      Blynk.connect(100);
    }
  }
}