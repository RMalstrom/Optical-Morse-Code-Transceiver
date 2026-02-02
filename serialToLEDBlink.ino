const int ledPin = 15;

const int timeBase = 100;
const int dotLength = 1 * timeBase;
const int dashLength = 3 * timeBase;
const int charSpacing = 1 * timeBase;
const int letterSpacing = 2 * timeBase;
const int wordSpacing = 7 * timeBase;

const String morseList[26] = { ".-", "-...", "-.-.", "-..", ".", "..-.", "--.", "....", "..", ".---", "-.-", ".-..", "--", "-.", "---", ".--.", "--.-", ".-.", "...", "-", "..-", "...-", ".--", "-..-", "-.--", "--.." };

void setup() {
  // put your setup code here, to run once:
  pinMode(ledPin, OUTPUT);
  Serial.begin(115200);
}

void loop() {

  while (Serial.available() > 0) {
    char data;
    int temp = Serial.read();
    if (temp == -1) {
      Serial.println("Error 003: Serial Error - Read -1. ");
    } else {
      data = temp;
      data = toupper(data);
    }

    if (data >= 'A' && data <= 'Z') {
      blinkLetter(morseList[data - 'A']);
      delay(letterSpacing);
    } else if (data == ' ') {
      delay(wordSpacing);
    } else if (data == '\n' || data == '\r') {
      Serial.println("Line Successfully Parsed! ");
    } else {
      Serial.println("Error 002: Failure to Parse Data. ");
    }
  }
}

void blinkLetter(String type) {

  for (int i = 0; i < type.length(); i++) {
    if (type[i] == '.') {
      digitalWrite(ledPin, HIGH);
      delay(dotLength);
      digitalWrite(ledPin, LOW);
      delay(charSpacing);
    } else if (type[i] == '-') {
      digitalWrite(ledPin, HIGH);
      delay(dashLength);
      digitalWrite(ledPin, LOW);
      delay(charSpacing);
    } else {
      Serial.println("Error 001: Invalid blinkLetter Call");
    }
  }
}
