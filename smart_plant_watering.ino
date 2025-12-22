// Smart Plant Watering System
// TinkerCad version

const int soilPin = A0;       //Датчик влажности
const int pumpPin = 9;        //база транзистора
const int redLed = 6;         //Красный LED
const int greenLed = 7;       //Зелёный LED
const int yellowLed = 8;

const int dryThreshold = 500; 
const int wetThreshold = 650;

const unsigned long pumpDuration = 5000; //5 секунд полива
unsigned long pumpStartTime = 0;
bool pumpActive = false;

//Флаги для однократных уведомлений
bool hasNotifiedDry = false;
bool hasNotifiedWet = false;

void setup() {
  pinMode(pumpPin, OUTPUT);
  pinMode(redLed, OUTPUT);
  pinMode(greenLed, OUTPUT);
  pinMode(yellowLed, OUTPUT);
  digitalWrite(yellowLed, LOW);
  
  digitalWrite(pumpPin, LOW); // Насос выключен по умолчанию
  
  Serial.begin(9600);
}

void loop() {
  int soilValue = analogRead(soilPin);
  
  //Serial.print("Soil moisture: ");
  //Serial.println(soilValue);
  Serial.print(soilValue);
  Serial.print(",");
  Serial.print(dryThreshold);
  Serial.print(",");
  Serial.println(wetThreshold);

  //if (soilValue < dryThreshold) {
  //  // полив
  //  digitalWrite(pumpPin, HIGH);
  //  digitalWrite(redLed, HIGH);
  //  digitalWrite(greenLed, LOW);
  //} else {
  //  // Почва влажная
  //  digitalWrite(pumpPin, LOW);
  //  digitalWrite(redLed, LOW);
  //  digitalWrite(greenLed, HIGH);
  //}
	if (!pumpActive && soilValue < dryThreshold) {
    pumpActive = true;
    pumpStartTime = millis();
    digitalWrite(pumpPin, HIGH);
    
    //мигаем желтым + сообщение
    if (!hasNotifiedDry) {
      //мигание 3 раза - отправка
      for (int i = 0; i < 3; i++) {
        digitalWrite(yellowLed, HIGH);
        delay(100);
        digitalWrite(yellowLed, LOW);
        delay(100);
      }
      Serial.println("Почва пересохла! Запускаю полив.");
      hasNotifiedDry = true;
      hasNotifiedWet = false;
    }
  }

  // Выключаем насос по истечении времени
  if (pumpActive && (millis() - pumpStartTime >= pumpDuration)) {
    pumpActive = false;
    digitalWrite(pumpPin, LOW);
    Serial.println("Полив завершён (5 сек).");
  }

  if (soilValue < dryThreshold) {
    digitalWrite(redLed, HIGH);
    digitalWrite(greenLed, LOW);
  } else if (soilValue > wetThreshold) {
    digitalWrite(redLed, LOW);
    digitalWrite(greenLed, HIGH);
    
    if (!hasNotifiedWet) {
      //мигание 2 раза - все ок
      for (int i = 0; i < 2; i++) {
        digitalWrite(yellowLed, HIGH);
        delay(200);
        digitalWrite(yellowLed, LOW);
        delay(100);
      }
      Serial.println("Почва влажная — полив не требуется.");
      hasNotifiedWet = true;
      hasNotifiedDry = false;
    }
  } else {
    
  }

  delay(500);
}