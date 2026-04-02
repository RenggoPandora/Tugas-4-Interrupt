// ================= PIN DEFINISI =================
#define CAR_RED     10
#define CAR_YELLOW   9
#define CAR_GREEN    8

#define PED_RED      6
#define PED_GREEN    5

#define BUTTON_PIN   2   // Interrupt 0 

// ================= VARIABEL GLOBAL =================
volatile bool pedestrianRequest = false;
unsigned long phaseStartTime = 0;

const unsigned long PED_TIME    = 8000; // 8 detik
const unsigned long YELLOW_TIME = 3000; // 3 detik

// ================= STATE MACHINE =================
enum State {
  CAR_GREEN_STATE,
  PEDESTRIAN_GREEN_STATE,
  CAR_YELLOW_STATE
};

State currentState = CAR_GREEN_STATE;

// ================= ISR (INTERRUPT) =================
void pedestrianButtonPressed() {
  // Tombol diterima saat kendaraan hijau
  if (currentState == CAR_GREEN_STATE) {
    pedestrianRequest = true;
  }
}

// ================= SETUP =================
void setup() {

  pinMode(CAR_RED, OUTPUT);
  pinMode(CAR_YELLOW, OUTPUT);
  pinMode(CAR_GREEN, OUTPUT);

  pinMode(PED_RED, OUTPUT);
  pinMode(PED_GREEN, OUTPUT);

  pinMode(BUTTON_PIN, INPUT_PULLUP);

  attachInterrupt(
    digitalPinToInterrupt(BUTTON_PIN),
    pedestrianButtonPressed,
    FALLING
  );

  // Kondisi awal
  digitalWrite(CAR_GREEN, HIGH);
  digitalWrite(CAR_RED, LOW);
  digitalWrite(CAR_YELLOW, LOW);

  digitalWrite(PED_RED, HIGH);
  digitalWrite(PED_GREEN, LOW);
}

// ================= LOOP =================
void loop() {
  unsigned long currentTime = millis();


  // ===== STATE 1: KENDARAAN HIJAU =====
  if (currentState == CAR_GREEN_STATE && pedestrianRequest) {
    pedestrianRequest = false;
    phaseStartTime = currentTime;

    digitalWrite(CAR_GREEN, LOW);
    digitalWrite(CAR_RED, HIGH);

    digitalWrite(PED_RED, LOW);
    digitalWrite(PED_GREEN, HIGH);

    currentState = PEDESTRIAN_GREEN_STATE;
  }

  // ===== STATE 2: PEDESTRIAN HIJAU =====
  else if (currentState == PEDESTRIAN_GREEN_STATE &&
           currentTime - phaseStartTime >= PED_TIME) {

    phaseStartTime = currentTime;

    digitalWrite(PED_GREEN, LOW);
    digitalWrite(PED_RED, HIGH);

    digitalWrite(CAR_YELLOW, HIGH);

    currentState = CAR_YELLOW_STATE;
  }

  // ===== STATE 3: KENDARAAN KUNING =====
  else if (currentState == CAR_YELLOW_STATE &&
           currentTime - phaseStartTime >= YELLOW_TIME) {

    digitalWrite(CAR_YELLOW, LOW);
    digitalWrite(CAR_RED, LOW);
    digitalWrite(CAR_GREEN, HIGH);

    currentState = CAR_GREEN_STATE;
  }
}