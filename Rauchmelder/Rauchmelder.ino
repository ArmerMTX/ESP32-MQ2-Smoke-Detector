#include <WiFi.h>
#include <WiFiManager.h>
#include <ArtronShop_LineNotify.h>
#define LINE_TOKEN "YOUR_TOKEN"  //Insert Your line Notify Token

#define MQ_PIN (35)
#define RL_VALUE (5)
#define RO_CLEAN_AIR_FACTOR (9.83)

int LPGVal;
int COVal;
int SMOKEVal;
int T = 0;  // Changed from #define to variable

#define CALIBARAION_SAMPLE_TIMES (50)
#define CALIBRATION_SAMPLE_INTERVAL (500)
#define READ_SAMPLE_INTERVAL (50)
#define READ_SAMPLE_TIMES (5)

#define GAS_LPG (0)
#define GAS_CO (1)
#define GAS_SMOKE (2)

float LPGCurve[3] = {2.3,0.21,-0.47};
float COCurve[3] = {2.3,0.72,-0.34};
float SmokeCurve[3] = {2.3,0.53,-0.44};
float Ro = 10;

float MQResistanceCalculation(int raw_adc) {
  if(raw_adc == 0) return 0;  // Prevent division by zero
  return (((float)RL_VALUE * (1023 - raw_adc) / raw_adc));
}

float MQCalibration(int mq_pin) {
  float val = 0;
  for (int i = 0; i < CALIBARAION_SAMPLE_TIMES; i++) {
    int raw = analogRead(mq_pin);
    if(raw == 0) {
      Serial.println("Warning: Sensor reading 0 during calibration");
      return -1;  // Error condition
    }
    val += MQResistanceCalculation(raw);
    delay(CALIBRATION_SAMPLE_INTERVAL);
  }
  val = val / CALIBARAION_SAMPLE_TIMES;
  if(val == 0) return -1;  // Error condition
  val = val / RO_CLEAN_AIR_FACTOR;
  return val;
}

float MQRead(int mq_pin) {
  float rs = 0;
  for (int i = 0; i < READ_SAMPLE_TIMES; i++) {
    rs += MQResistanceCalculation(analogRead(mq_pin));
    delay(READ_SAMPLE_INTERVAL);
  }
  return rs / READ_SAMPLE_TIMES;
}

int MQGetGasPercentage(float rs_ro_ratio, int gas_id) {
  if(rs_ro_ratio <= 0) return 0;  // Prevent invalid calculations
  if (gas_id == GAS_LPG) {
    return MQGetPercentage(rs_ro_ratio, LPGCurve);
  } else if (gas_id == GAS_CO) {
    return MQGetPercentage(rs_ro_ratio, COCurve);
  } else if (gas_id == GAS_SMOKE) {
    return MQGetPercentage(rs_ro_ratio, SmokeCurve);
  }
  return 0;
}

int MQGetPercentage(float rs_ro_ratio, float *pcurve) {
  if(rs_ro_ratio <= 0) return 0;
  float val = ((log(rs_ro_ratio) - pcurve[1]) / pcurve[2]) + pcurve[0];
  return (int)pow(10, val);
}

void setup() {
  Serial.begin(115200);
  LINE.begin(LINE_TOKEN);
  
  Serial.print("Calibrating...\n");
  Ro = MQCalibration(MQ_PIN);
  if(Ro <= 0) {
    Serial.println("Calibration failed! Check sensor connection");
    while(1) delay(1000);  // Halt execution
  }
  Serial.print("Calibration is done...\n"); 
  Serial.print("Ro=");
  Serial.print(Ro);
  Serial.print("kohm");
  Serial.print("\n");

  WiFiManager wm;
  bool res = wm.autoConnect("YOUR_WIFI_Name", "PASSWORD"); //Enter WIFI ssid and password for set up wifi for enter wifi password useful if you usually change location
  if(!res) {
    Serial.println("Failed to connect");
  } else {
    Serial.println("connected...yeey :)");
  }
  
  delay(5000);
  pinMode(5, OUTPUT);
  digitalWrite(5, HIGH);
  Serial.print("Initial free heap: ");
  Serial.print(ESP.getFreeHeap());
  Serial.println(" bytes");
}

void loop() {
  float rs = MQRead(MQ_PIN);
  if(rs <= 0) {
    Serial.println("Error reading sensor");
    delay(1000);
    return;
  }
  
  LPGVal = MQGetGasPercentage(rs/Ro, GAS_LPG);
  COVal = MQGetGasPercentage(rs/Ro, GAS_CO);
  SMOKEVal = MQGetGasPercentage(rs/Ro, GAS_SMOKE);
  
  Serial.print("LPG:"); Serial.print(LPGVal); Serial.print("ppm    ");
  Serial.print("CO:"); Serial.print(COVal); Serial.print("ppm    ");
  Serial.print("SMOKE:"); Serial.print(SMOKEVal); Serial.print("ppm\n");
  
  if (COVal >= 6 && T == 0) {
    digitalWrite(5, LOW);
    delay(200);
    digitalWrite(5, HIGH);
    LINE.send("Your House is On FIRE !!!!!");
    T = T + 1;  // Fixed assignment
  }
  else if (COVal >= 6 && T == 1) {
    digitalWrite(5, LOW);
    delay(200);
    digitalWrite(5, HIGH);
  }
  else if (COVal > 0 && COVal <= 5 && T == 1) {
    digitalWrite(5, HIGH);
    LINE.send("Your House Is SAFE FORNOW");
    T = T - 1;  // Fixed assignment
  }
  
  delay(1000);  // Add delay to prevent flooding
}