const int trigPin2 = 7; 
const int echoPin2 = 6; 
const int trigPin1 = 3;
const int echoPin1 = 2;
const int trigPin = 5;
const int echoPin = 4;

const int buzzer = 11;// koppling till själva buzzern


const int yellowLED  = 12;
const int redLED = 8;

const int motor1 = 9;
const int motor2 = 10;

long duration;
double distance;
long duration1;
double distance1;
long duration2;
double distance2;

double maxDistanceInches = 12; // det ska bara läsa 12 iches och allt annat ska ignoreras


unsigned long stopStartTime = 0;
bool isStopped = false;

// funktion som läser sensor stabilt med timeout 
double readSensor(int trig, int echo) {
  digitalWrite(trig, LOW);
  delayMicroseconds(2);

  digitalWrite(trig, HIGH);
  delayMicroseconds(10);
  digitalWrite(trig, LOW);

  long d = pulseIn(echo, HIGH, 20000); // timeout 20ms 

  if (d == 0) {
    return 999; // betyder ingen mätning 
  }

  double dist = d * 0.034 / 2; // räknar ut längden i cm
  dist = dist / 2.54;          // gör cm till inches

  return dist;
}


void setup() {
  pinMode(trigPin2, OUTPUT); // gör det till en output
  pinMode(echoPin2, INPUT); // gör det till en input
  pinMode(trigPin1, OUTPUT); // gör det till en output
  pinMode(echoPin1, INPUT); // gör det till en input
  pinMode(trigPin, OUTPUT); // gör det till en output
  pinMode(echoPin, INPUT); // gör det till en input
  pinMode(buzzer, OUTPUT);
 
  pinMode(yellowLED, OUTPUT);
  pinMode(redLED, OUTPUT);
  digitalWrite(buzzer, LOW); // gör den till low 

  digitalWrite(yellowLED, LOW);
  digitalWrite(redLED, LOW);
  Serial.begin(9600); // Startar den serial communication
 pinMode(motor1,OUTPUT);
 pinMode(motor2,OUTPUT);
}


void loop() {

  // läser alla tre sensorerna 
  distance  = readSensor(trigPin,  echoPin);
  delay(20); // TILLAGT paus så sensorer inte stör varandra
  distance1 = readSensor(trigPin1, echoPin1);
  delay(20);
  distance2 = readSensor(trigPin2, echoPin2);
  delay(20);

  // välj minsta avståndet
  double minDistance = min(distance, min(distance1, distance2));


  
  if(minDistance < (maxDistanceInches* 0.66))
    digitalWrite(yellowLED, HIGH);
  else
    digitalWrite(yellowLED, LOW);
  
   if(minDistance < (maxDistanceInches * 0.33)){
    digitalWrite(redLED, HIGH);
    digitalWrite(buzzer, HIGH); // gör så att buzzern låter 
   }
   else{
   digitalWrite(redLED, LOW);
   digitalWrite(buzzer,LOW); // gör att det inte låter 
   }
  
  // skriver hur långt det är i mellan i Serial Monitor
  Serial.print("Sensor1: ");
  Serial.print(distance);
  Serial.print("   Sensor2: ");
  Serial.print(distance1);
  Serial.print("   Sensor3: ");
  Serial.print(distance2);
  Serial.print("   MIN: ");
  Serial.println(minDistance);




// Hinder rakt fram  stanna
if (distance < 30) {

  digitalWrite(motor1, LOW);
  digitalWrite(motor2, LOW);

  // starta timer när den stannar
  if (!isStopped) {
    stopStartTime = millis();
    isStopped = true;
  }

  // stått still i 0.5 sekund  sväng vänster
  if (millis() - stopStartTime >= 500) {
    digitalWrite(motor1, HIGH); // vänster hjul kör
    digitalWrite(motor2, LOW);  // höger hjul står
    delay(1000);   // vänta i 1 sek 
  }
}

// Hinder till vänster  kör höger
else if (distance1 < 6) {
  digitalWrite(motor1, LOW);
  digitalWrite(motor2, HIGH);
  isStopped = false;
}

// Hinder till höger  kör vänster
else if (distance2 < 6) {
  digitalWrite(motor1, HIGH);
  digitalWrite(motor2, LOW);
  isStopped = false;
}

// Fritt fram
else {
  digitalWrite(motor1, HIGH);
  digitalWrite(motor2, HIGH);
  isStopped = false;
}


}
