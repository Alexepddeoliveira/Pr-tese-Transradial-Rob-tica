// ==========================================
// PINOS DO SHIELD
// ==========================================
const int MOTOR_LATCH = 12;
const int MOTOR_CLK = 4;
const int MOTOR_ENABLE = 7;
const int MOTOR_DATA = 8;

const int PWM_MOTOR_2 = 11;
const int PWM_MOTOR_3 = 5;

// Potência (0 a 255)
const int POTENCIA_MAXIMA = 255; 

char comandoSerial = 'A'; 

// ==========================================
// COMUNICAÇÃO COM O SHIELD
// ==========================================
void atualizarShield(byte comandos) {
  digitalWrite(MOTOR_LATCH, LOW);
  shiftOut(MOTOR_DATA, MOTOR_CLK, MSBFIRST, comandos);
  digitalWrite(MOTOR_LATCH, HIGH);
}

// ==========================================
// MOTOR 2
// ==========================================
void m2GirarNormal() {
  atualizarShield(0x02); 
  analogWrite(PWM_MOTOR_2, POTENCIA_MAXIMA);
}

void m2GirarInvertido() {
  atualizarShield(0x10); 
  analogWrite(PWM_MOTOR_2, POTENCIA_MAXIMA);
}

void m2Parar() {
  analogWrite(PWM_MOTOR_2, 0);
  atualizarShield(0x00); 
}

// ==========================================
// MOTOR 3
// ==========================================
void m3GirarNormal() {
  atualizarShield(0xC0); 
  analogWrite(PWM_MOTOR_3, POTENCIA_MAXIMA);
}

void m3GirarInvertido() {
  atualizarShield(0x20); 
  analogWrite(PWM_MOTOR_3, POTENCIA_MAXIMA);
}

void m3Parar() {
  analogWrite(PWM_MOTOR_3, 0);
  atualizarShield(0x00); 
}
//========================================

void setup() {
  pinMode(MOTOR_LATCH, OUTPUT);
  pinMode(MOTOR_ENABLE, OUTPUT);
  pinMode(MOTOR_CLK, OUTPUT);
  pinMode(MOTOR_DATA, OUTPUT);
  pinMode(PWM_MOTOR_2, OUTPUT);
  pinMode(PWM_MOTOR_3, OUTPUT);
  
  digitalWrite(MOTOR_ENABLE, LOW); 
  
  Serial.begin(9600);
  
  Serial.println("--- Sistema da Protese Iniciado ---");
  Serial.println("M2: Q (Normal), Z (Invertido), A (Parar)");
  Serial.println("M3: W (Normal), X (Invertido), S (Parar)");
  
  analogWrite(PWM_MOTOR_3, 0); 
  m2Parar(); 
}

// ==========================================

void loop() {
  if (Serial.available() > 0) {
    char caractereLido = Serial.read();
    
    if (caractereLido != '\n' && caractereLido != '\r') {
      
      Serial.print("Recebido o comando: ");
      Serial.println(caractereLido);
      
      if (caractereLido == 'Q' || caractereLido == 'q' ||
          caractereLido == 'Z' || caractereLido == 'z' ||
          caractereLido == 'A' || caractereLido == 'a' ||
          caractereLido == 'W' || caractereLido == 'w' ||
          caractereLido == 'X' || caractereLido == 'x' ||
          caractereLido == 'S' || caractereLido == 's') {
        
        comandoSerial = caractereLido; 
        Serial.println("-> Comando valido aceito!");
      } else {
        Serial.println("-> Erro: Comando invalido ignorado.");
      }
    }
  }

  // MOTOR 2
  if (comandoSerial == 'Q' || comandoSerial == 'q') {
    m2GirarNormal(); 
  } 
  else if (comandoSerial == 'Z' || comandoSerial == 'z') {
    m2GirarInvertido(); 
  } 
  else if (comandoSerial == 'A' || comandoSerial == 'a') {
    m2Parar(); 
  }
  
  // MOTOR 3
  else if (comandoSerial == 'W' || comandoSerial == 'w') {
    m3GirarNormal();
  }
  else if (comandoSerial == 'X' || comandoSerial == 'x') {
    m3GirarInvertido();
  }
  else if (comandoSerial == 'S' || comandoSerial == 's') {
    m3Parar();
  }
}
