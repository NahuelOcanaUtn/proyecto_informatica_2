
int trig1 = 10;
int eco1 = 9;

int trig2 = 6;
int eco2 = 5;

int trig3 = 11;
int eco3 = 3;

int ledv1 = 2;
int ledv2 = 4;
int ledv3 = 7;

long duracion1;
long duracion2;
long duracion3;

float distancia1;
float distancia2;
float distancia3;

float nivel1;
float nivel2;
float nivel3;

const int alturaTanque = 400;

bool valvulaAbierta1 = false;
bool valvulaAbierta2 = false;
bool valvulaAbierta3 = false;

float umbral1 = 80.0;
float umbral2 = 75.0;
float umbral3 = 85.0;


void recibirUmbral() {

  if (Serial.available() > 0) {

    String comando = Serial.readStringUntil('\n');
    comando.trim();

    int primeraComa = comando.indexOf(',');
    int segundaComa = comando.indexOf(',', primeraComa + 1);

    if (primeraComa > 0 && segundaComa > primeraComa) {

      String tipo = comando.substring(0, primeraComa);

      int idTanque = comando.substring(
        primeraComa + 1, segundaComa
      ).toInt();

      float nuevoUmbral = comando.substring(
        segundaComa + 1
      ).toFloat();

      if (tipo == "U" && idTanque >= 1 && idTanque <= 3 &&
          nuevoUmbral >= 0 && nuevoUmbral <= 100) {

        if (idTanque == 1) {
          umbral1 = nuevoUmbral;
        }
        else if (idTanque == 2) {
          umbral2 = nuevoUmbral;
        }
        else if (idTanque == 3) {
          umbral3 = nuevoUmbral;
        }

      }
    }
  }
}

void setup() {
   Serial.begin(9600);
  pinMode(trig1, OUTPUT);
  pinMode(eco1, INPUT);

  pinMode(trig2, OUTPUT);
  pinMode(eco2, INPUT);

  pinMode(trig3, OUTPUT);
  pinMode(eco3, INPUT);

  pinMode(ledv1, OUTPUT);
  pinMode(ledv2, OUTPUT);
  pinMode(ledv3, OUTPUT);

  digitalWrite(ledv1, LOW);
  digitalWrite(ledv2, LOW);
  digitalWrite(ledv3, LOW);
}

void loop() {
  
//recibir umbrales
  recibirUmbral();

  // Medicion del sensor ultrasonico 1
  digitalWrite(trig1, LOW);
  delayMicroseconds(2);

  digitalWrite(trig1, HIGH);
  delayMicroseconds(10);

  digitalWrite(trig1, LOW);

  duracion1 = pulseIn(eco1, HIGH, 30000);//Esta instrucción mide cuánto tiempo permanece en HIGH el pin eco y 30000us el tiempo maximo de espera cuando recibe la señal pasa a low eco.

  // Medicion del sensor ultrasonico 2
  digitalWrite(trig2, LOW);
  delayMicroseconds(2);

  digitalWrite(trig2, HIGH);
  delayMicroseconds(10);

  digitalWrite(trig2, LOW);

  duracion2 = pulseIn(eco2, HIGH, 30000);//Esta instrucción mide cuánto tiempo permanece en HIGH el pin eco y 30000us el tiempo maximo de espera cuando recibe la señal pasa a low eco.

// Medicion del sensor ultrasonico 3
  digitalWrite(trig3, LOW);
  delayMicroseconds(2);

  digitalWrite(trig3, HIGH);
  delayMicroseconds(10);

  digitalWrite(trig3, LOW);

  duracion3 = pulseIn(eco3, HIGH, 30000);//Esta instrucción mide cuánto tiempo permanece en HIGH el pin eco y 30000us el tiempo maximo de espera cuando recibe la señal pasa a low eco.


 //Distancia 1

  distancia1 = duracion1 / 58.2;

  //Distancia 2

  distancia2 = duracion2 / 58.2;
  //Distancia 3

  distancia3 = duracion3 / 58.2;


  // Calculo del porcentaje de agua 1
  nivel1 = (alturaTanque - distancia1) * 100.0 / alturaTanque;

  nivel1 = constrain(nivel1, 0, 100);  //limitamos el valor de la variable

  // Calculo del porcentaje de agua 2
  nivel2 = (alturaTanque - distancia2) * 100.0 / alturaTanque;

  nivel2 = constrain(nivel2, 0, 100);  //limitamos el valor de la variable

  // Calculo del porcentaje de agua 3
  nivel3 = (alturaTanque - distancia3) * 100.0 / alturaTanque;

  nivel3 = constrain(nivel3, 0, 100);  //limitamos el valor de la variable
  

  // Control de la valvula con histeresis 1
  if (nivel1 >= umbral1) {
    valvulaAbierta1 = true;
  }

  if (nivel1 <= 25) {
    valvulaAbierta1 = false;
  }

  digitalWrite(ledv1, valvulaAbierta1 ? HIGH : LOW);

    // Control de la valvula con histeresis 2
  if (nivel2 >= umbral2) {
    valvulaAbierta2 = true;
  }

  if (nivel2 <= 25) {
    valvulaAbierta2 = false;
  }

  digitalWrite(ledv2, valvulaAbierta2 ? HIGH : LOW);

 

    // Control de la valvula con histeresis 3
  if (nivel3>= umbral3) {
    valvulaAbierta3 = true;
  }

  if (nivel3<= 25) {
    valvulaAbierta3 = false;
  }

  digitalWrite(ledv3, valvulaAbierta3 ? HIGH : LOW);


// Enviar niveles a Processing
  Serial.print("M,");
Serial.print(nivel1, 1);
Serial.print(",");
Serial.print(nivel2, 1);
Serial.print(",");
Serial.print(nivel3, 1);
Serial.print(valvulaAbierta1, 1);
Serial.print(valvulaAbierta2, 1);
Serial.print(valvulaAbierta3, 1);
Serial.println(",F");

 

  delay(500);
}
