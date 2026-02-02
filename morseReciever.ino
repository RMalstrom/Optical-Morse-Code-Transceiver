const int sensorPin = 32;
const int buttonPin = 35;

const int timeBase = 100;
const int dotLengthMin = timeBase * 0.5;
const int dotLengthMax = timeBase * 1.5;
const int dashLengthMin = timeBase * 2.5;
const int dashLengthMax = timeBase * 3.5;
const int symbolSpacingMin = timeBase * 0.5;
const int symbolSpacingMax = timeBase * 1.5;
const int letterSpacingMin = timeBase * 2.5;
const int letterSpacingMax = timeBase * 3.5;
const int wordSpacingMin = timeBase * 6.5;
const int wordSpacingMax = timeBase * 7.5;

int highThreshold = 750;
int lowThreshold = 350;

bool previousState = 0;

unsigned long lastChangeTime;
bool currentState;


String pattern = "";
String currentWord = "";
String finalStatement = "";
const String morseList[26] = { ".-", "-...", "-.-.", "-..", ".", "..-.", "--.", "....", "..", ".---", "-.-", ".-..", "--", "-.", "---", ".--.", "--.-", ".-.", "...", "-", "..-", "...-", ".--", "-..-", "-.--", "--.." };

void setup() {
  pinMode(sensorPin, INPUT);
  pinMode(buttonPin, INPUT);
  Serial.begin(115200);
  lastChangeTime = millis();
}

bool newLineDone = 0;
void loop() {

  delay(2);
  int sensorValue = analogRead(sensorPin);

  unsigned long currentTime;
  unsigned long duration;

  if (sensorValue >= highThreshold) {
    currentState = 1;
    newLineDone = 0;
  } else if (sensorValue <= lowThreshold) {
    currentState = 0;
  } else {
    currentState = previousState;
  }

  if (currentState != previousState) {

    currentTime = millis();
    duration = currentTime - lastChangeTime;

    if (previousState == 1) {
      
      if (duration >= dotLengthMin && duration <= dotLengthMax) {
        //Serial.print("Dot Detected! Duration was: ");
        //Serial.println(duration);
        pattern = pattern + ".";
      } else if (duration >= dashLengthMin && duration <= dashLengthMax) {
        //Serial.print("Dash Detected! Duration was: ");
        //Serial.println(duration);
        pattern = pattern + "-";
      } else {
        Serial.print("Abnormally Long Dash Detected");
      }
    } else {

      if (duration >= symbolSpacingMin && duration <= symbolSpacingMax) {
        //Serial.print("New Symbol Detected! Duration was: ");
        //Serial.println(duration);
      } else if (duration >= letterSpacingMin && duration <= letterSpacingMax) {
        //Serial.print("New Letter Detected! Duration was: ");
        //Serial.println(duration);

        searchMorse();


      } else {
        //Serial.print("New Word Detected! Duration was: ");
        //Serial.println(duration);

        searchMorse();
        Serial.print(" ");
      }
    }

    lastChangeTime = currentTime;
    previousState = currentState;
  }
  
  if (currentState == 0 && pattern.length() > 0 && millis() - lastChangeTime > letterSpacingMin) {
    searchMorse();
  } else if (millis() - lastChangeTime > (wordSpacingMax * 2.5) && newLineDone == 0){
    Serial.println("");
    newLineDone = 1;
  }
}

void searchMorse() {
  bool found = false;

  if (pattern.length() == 0) {
    return;
  }

    for (int i = 0; i < 26; i++) {

      if (pattern == morseList[i]) {
        char letter = 'A' + i;
        Serial.print(letter);
        found = true;
        pattern = "";
        break;
      }
    }
  if (!found) {
    Serial.print("?");
    pattern = "";
  }
}
