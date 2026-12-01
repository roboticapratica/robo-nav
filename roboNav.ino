/**
  Robô NAV L293D (desvia obstáculos)
  @author Professor José de Assis
  @version 1.2
  @link https://github.com/roboticapratica/robo-nav

  @see
  Lógica principal do robô:
  LER DISTÂNCIA ->
  LIVRE (> 25 cm)     : FRENTE -> REPETIR
  OBSTÁCULO (2x)      : PARAR -> RECUAR -> GIRAR -> PARAR -> REPETIR
  LEITURA INVÁLIDA    : PARAR -> NOVA LEITURA
*/

// Sensor ultrassônico
#define pinoEcho 11  // recebe o pulso
#define pinoTrig 12  // envia o pulso

// LED indicador
#define pinoLed 13

// Motores
// Dica: ajustar com o comando frente
#define motorEsqA 5
#define motorEsqB 6
#define motorDirA 10
#define motorDirB 9

// Velocidade dos motores (0 a 255)
// Dica: ajustar com o comando frente
int velocidadeMotorEsq = 165;
int velocidadeMotorDir = 110;

// Variáveis de apoio à lógica principal ============

// Distância mínima para desviar (cm)
int distanciaMinima = 25;

// Contador de leituras com obstáculo
int leiturasObstaculo = 0;

// Controle do sentido e do tempo de giro
bool sentidoDireita = true;
bool giro180 = false;

// Tempos de giro (ms)
int tempoGiro90 = 400;   // ajustar (giro de 90 graus)
int tempoGiro180 = 750;  // ajustar (giro de 180 graus)

// setup
void setup() {
  pinMode(pinoLed, OUTPUT);
  pinMode(pinoTrig, OUTPUT);
  pinMode(pinoEcho, INPUT);
  pinMode(motorEsqA, OUTPUT);
  pinMode(motorEsqB, OUTPUT);
  pinMode(motorDirA, OUTPUT);
  pinMode(motorDirB, OUTPUT);
  Serial.begin(9600);
}

// loop
void loop() {
  // Ler distância do sensor
  int distancia = lerDistancia();

  // Mostrar distância no Monitor Serial
  if (distancia > 0) {
    Serial.print("Distância: ");
    Serial.print(distancia);
    Serial.println(" cm");

    // Verificar obstáculo
    if (distancia <= distanciaMinima) {
      leiturasObstaculo++;
    } else {
      leiturasObstaculo = 0;
    }

    // Confirmar obstáculo com duas leituras
    if (leiturasObstaculo >= 2) {
      digitalWrite(pinoLed, HIGH);

      parar();
      delay(150);
      re();
      delay(250);
      parar();
      delay(150);

      // Alternar sentido do giro
      if (sentidoDireita == true) {
        girarDireita();
      } else {
        girarEsquerda();
      }

      // Alternar tempo do giro
      if (giro180 == true) {
        delay(tempoGiro180);
      } else {
        delay(tempoGiro90);
      }

      parar();

      // Inverter sentido e tempo de giro
      sentidoDireita = !sentidoDireita;
      giro180 = !giro180;

      leiturasObstaculo = 0;

    } else {
      digitalWrite(pinoLed, LOW);
      frente();
    }

  } else {
    Serial.println("Sem leitura válida!");
    parar();
  }

  // Intervalo entre medições
  delay(60);
}

// Função para ler o sensor e retornar a distância em cm
int lerDistancia() {
  // Iniciar o trig desligado
  digitalWrite(pinoTrig, LOW);
  delayMicroseconds(2);

  // Enviar pulso de 10 microsegundos
  digitalWrite(pinoTrig, HIGH);
  delayMicroseconds(10);
  digitalWrite(pinoTrig, LOW);

  // Ler o tempo de duração do retorno
  long duracaoPulso = pulseIn(pinoEcho, HIGH, 30000);

  // Verificar se houve retorno
  if (duracaoPulso == 0) {
    return 0;
  }

  // Converter para centímetros
  int distancia = duracaoPulso / 58;

  // Descartar leituras muito altas
  if (distancia > 300) {
    return 0;
  }

  return distancia;
}

// Motores =======================================

// Movimentar para frente
void frente() {
  analogWrite(motorEsqA, velocidadeMotorEsq);
  digitalWrite(motorEsqB, LOW);
  analogWrite(motorDirA, velocidadeMotorDir);
  digitalWrite(motorDirB, LOW);
}

// Movimentar para trás
void re() {
  analogWrite(motorEsqB, velocidadeMotorEsq);
  digitalWrite(motorEsqA, LOW);
  analogWrite(motorDirB, velocidadeMotorDir);
  digitalWrite(motorDirA, LOW);
}

// Parar os motores
void parar() {
  digitalWrite(motorEsqA, LOW);
  digitalWrite(motorEsqB, LOW);
  digitalWrite(motorDirA, LOW);
  digitalWrite(motorDirB, LOW);
}

// Girar para a esquerda
void girarEsquerda() {
  analogWrite(motorEsqB, velocidadeMotorEsq);
  digitalWrite(motorEsqA, LOW);
  analogWrite(motorDirA, velocidadeMotorDir);
  digitalWrite(motorDirB, LOW);
}

// Girar para a direita
void girarDireita() {
  analogWrite(motorEsqA, velocidadeMotorEsq);
  digitalWrite(motorEsqB, LOW);
  analogWrite(motorDirB, velocidadeMotorDir);
  digitalWrite(motorDirA, LOW);
}
