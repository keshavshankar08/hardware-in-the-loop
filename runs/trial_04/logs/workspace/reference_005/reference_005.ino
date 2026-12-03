const int buttonPin = 2;    
const int ledPin = 3;        
int buttonState;            
int lastButtonState = HIGH; 
int ledState = HIGH;         
unsigned long lastDebounceTime = 0;  
unsigned long debounceDelay = 50;    
void setup() {
  pinMode(buttonPin, INPUT_PULLUP);  
  pinMode(ledPin, OUTPUT);
  digitalWrite(ledPin, ledState);
}
void loop() {
  int reading = digitalRead(buttonPin);
  if (reading != lastButtonState) {
    lastDebounceTime = millis();
  }
  if ((millis() - lastDebounceTime) > debounceDelay) {
    if (reading != buttonState) {
      buttonState = reading;
      if (buttonState == LOW) {
        ledState = !ledState;  
        digitalWrite(ledPin, ledState);
      }
    }
  }
  lastButtonState = reading;
}
