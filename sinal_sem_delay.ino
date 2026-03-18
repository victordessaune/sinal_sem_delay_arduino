long intervalo = 6000;

bool ciclo = false;

int estado = 0;

unsigned long tempo_inicial = 0;

void detectar_botao();

void setup() {
  pinMode(2, INPUT_PULLUP); // botão
  pinMode(8, OUTPUT); // vermelho carro
  pinMode(9, OUTPUT); // amarelo carro
  pinMode(10, OUTPUT); // verde carro
  pinMode(11, OUTPUT); // vermelho pedestre
  pinMode(12, OUTPUT); // verde pedestre

  attachInterrupt(0, detectar_botao, RISING);

}

void loop() {

  unsigned long tempo_final = millis();

  if (!ciclo){ // carro --> verde | pedestre --> vermelho

    digitalWrite(8, LOW);
    digitalWrite(10, HIGH);
    digitalWrite(11, HIGH);

  } else {

    if (tempo_final - tempo_inicial >= intervalo){

      if (estado == 0){ // carro --> amarelo
        intervalo = 1000;
        estado = 1;
        digitalWrite(10, LOW);
        digitalWrite(9, HIGH);
        tempo_inicial = tempo_final; 
      } else if (estado == 1){ // carro --> vermelho | pedestre --> verde
        digitalWrite(9, LOW);
        digitalWrite(8, HIGH);
        digitalWrite(11, LOW);
        digitalWrite(12, HIGH);
        intervalo = 3000;
        estado = 2;
        tempo_inicial = tempo_final; 
      } else if (estado == 2){ // carro --> vermelho | pedestre --> piscando vermelho
        digitalWrite(12, LOW);
        digitalWrite(8, HIGH);
        intervalo = 2000;
        estado = 3;
        tempo_inicial = tempo_final; 
      } else{
        estado = 0;
        intervalo = 6000;
        ciclo = false;
      }
    }

    if (estado == 3){digitalWrite(11, (millis()/100) % 2);}
  }
}

void detectar_botao(){
  if (!ciclo){
    tempo_inicial = millis();
    ciclo = true; 
  }
}