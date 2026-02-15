// === Pin Configuration ===
const int trigPin = 7;
const int echoPin = 6;
const int ENA = 5;   // PWM for motor speed
const int IN1 = 4;   // Motor direction
const int IN2 = 3;

// === Physical Constants ===
const float g = 9.81;
const float ms = 0.0027;         // Ball mass (kg)
const float Ib = 7.2e-7;         // Ball inertia (kg·m²)
const float beam_length = 0.23;  // Beam usable length (m)

// === PID Controller Gains (Position loop) ===
float Kp = 8;
float Ki = 0;
float Kd = 3;

// === PD Controller Gains (Beam control loop) ===
float beam_Kp = 15;
float beam_Kd = 5;

// === Control Variables ===
float r_desired = beam_length / 2.0;  // Center point (10.5 cm)
float error_sum = 0;
float r_dot = 0, last_r = 0;
float theta = 0.0, last_theta = 0.0;
float theta_dot = 0.0;

float dt = 0.01; // 10 ms loop
unsigned long last_time = 0;

void setup() {
  Serial.begin(9600);

  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);

  // Stop motor initially
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  analogWrite(ENA, 0);

  last_time = millis();
}

void loop() {
  unsigned long now = millis();
  if ((now - last_time) >= dt * 1000) {
    last_time = now;

    // === 1. Ball Position via Ultrasonic Sensor ===
    float r = readBallPosition();       // in meters
    r_dot = (r - last_r) / dt;

    // === 2. Outer PID: Ball position → desired beam angle ===
    float error = r_desired - r;

    // Deadzone to avoid jitter near center
    if (abs(error) < 0.005) {
      error = 0;
      r_dot = 0;
    }

    error_sum += error * dt;
    error_sum = constrain(error_sum, -0.5, 0.5);

    float theta_ref = Kp * error + Ki * error_sum - Kd * r_dot;
    theta_ref = constrain(theta_ref, radians(-45), radians(45));

    // === 3. Inner PD: Beam angle → torque → PWM ===
    theta_dot = (theta - last_theta) / dt;
    float beam_error = theta_ref - theta;
    float beam_error_dot = -theta_dot;

    float tau = beam_Kp * beam_error + beam_Kd * beam_error_dot + ms * g * r * cos(theta);

    // === 4. Motor Control ===
    float pwm_val = abs(tau) * 3000; // Tune this gain if needed
    pwm_val = constrain(pwm_val, 0, 255);

    if (tau > 0) {
      digitalWrite(IN1, HIGH);
      digitalWrite(IN2, LOW);
    } else {
      digitalWrite(IN1, LOW);
      digitalWrite(IN2, HIGH);
    }
    analogWrite(ENA, pwm_val);

    // === 5. Update States ===
    last_r = r;
    last_theta = theta;

    // === 6. Debug Output ===
    Serial.print("Ball_Pos: "); Serial.print(r * 100, 1); Serial.print(" cm\t");
    Serial.print("Target: "); Serial.print(r_desired * 100, 1); Serial.print(" cm\t");
    Serial.print("Theta_ref: "); Serial.print(degrees(theta_ref), 2); Serial.print(" deg\t");
    Serial.print("PWM: "); Serial.println(pwm_val);
  }
}

// === Averaged Ball Position from Ultrasonic Sensor (meters) ===
float readBallPosition() {
  float total = 0;
  for (int i = 0; i < 5; i++) {
    total += singleRead();
    delay(2); // short gap to avoid echo overlap
  }
  return total / 5.0;
}

float singleRead() {
  digitalWrite(trigPin, LOW); delayMicroseconds(2);
  digitalWrite(trigPin, HIGH); delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH, 20000);  // Timeout after 20 ms
  float cm = duration * 0.0343 / 2.0;
  cm = constrain(cm, 0.0, 21.0);  // Clamp to physical beam size
  return cm / 100.0;              // Convert to meters
}
