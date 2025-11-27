// =======================
// CONFIGURAÇÃO DOS MOTORES (COM PWM)
// =======================
#define in1 9     // Motor Esquerdo
#define in2 10
#define in3 5     // Motor Direito
#define in4 6

// =======================
// SENSORES
// =======================
#define L_S A0    // Sensor Esquerdo
#define R_S A1    // Sensor Direito

// =======================
// VELOCIDADES
// =======================
int velFrente = 160;
int velCurva  = 190;   // curva reforçada
int velLenta  = 120;

int lastDir = 0;  // 0 = esquerda | 1 = direita

// =======================
// SETUP
// =======================
void setup() {
  pinMode(L_S, INPUT);
  pinMode(R_S, INPUT);
  pinMode(in1, OUTPUT);
  pinMode(in2, OUTPUT);
  pinMode(in3, OUTPUT);
  pinMode(in4, OUTPUT);
  delay(300);
}

// =======================
// LOOP PRINCIPAL
// =======================
void loop() {
  int L = digitalRead(L_S);
  int R = digitalRead(R_S);

  // 1. Linha reta
  if (L == 0 && R == 0) {
    motores(velFrente, velFrente);
  }

  // 2. Curva direita
  else if (L == 0 && R == 1) {
    motores(velCurva, 0);
    lastDir = 1;
  }

  // 3. Curva esquerda
  else if (L == 1 && R == 0) {
    motores(0, velCurva);
    lastDir = 0;
  }

  // 4. Perdeu a linha → usa memória
  else if (L == 1 && R == 1) {
    if (lastDir == 1) motores(velCurva, 0);
    else motores(0, velCurva);
  }

  delay(8); // responde rápido
}

// =======================
// FUNÇÃO UNIVERSAL DOS MOTORES
// =======================
void motores(int velE, int velD) {
  // Motor Esquerdo
  if (velE > 0) {
    digitalWrite(in1, LOW);
    analogWrite(in2, velE);
  } else {
    digitalWrite(in1, LOW);
    digitalWrite(in2, LOW);
  }

  // Motor Direito
  if (velD > 0) {
    analogWrite(in3, velD);
    digitalWrite(in4, LOW);
  } else {
    digitalWrite(in3, LOW);
    digitalWrite(in4, LOW);
  }
}
