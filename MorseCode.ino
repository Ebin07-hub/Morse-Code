#define LED_PIN 9
#define NEXT_BUTTON_PIN 2
#define REPLAY_BUTTON_PIN 3

// Correct Morse code for letters A, R, T
const char *morseCode[] = {
  ".-",   // A
  ".-.",  // R
  "-"     // T
};

char letters[] = {'A', 'R', 'T'};  
int teamIndex = 0;   // Current team
int lastTeamIndex = -1;  // Track last displayed letter

void setup() {
  pinMode(LED_PIN, OUTPUT);
  pinMode(NEXT_BUTTON_PIN, INPUT_PULLUP);
  pinMode(REPLAY_BUTTON_PIN, INPUT_PULLUP);
  Serial.begin(9600);
  
  Serial.println("Press NEXT button to start.");
}

void loop() {
  if (digitalRead(NEXT_BUTTON_PIN) == LOW) {  // Next team button
    delay(200);
    while (digitalRead(NEXT_BUTTON_PIN) == LOW);  // Wait for release
    delay(200);

    teamIndex = (teamIndex + 1) % 3;  // Cycle between 0,1,2 (A, R, T)
    showMorseForCurrentTeam();
  }

  if (digitalRead(REPLAY_BUTTON_PIN) == LOW) {  // Replay button
    delay(200);
    while (digitalRead(REPLAY_BUTTON_PIN) == LOW);
    delay(200);

    showMorseForCurrentTeam();  // Replay same Morse code
  }
  //digitalWrite(REPLAY_BUTTON_PIN,HIGH);
  //digitalWrite(NEXT_BUTTON_PIN,HIGH);
}

void showMorseForCurrentTeam() {
  Serial.print("Team ");
  Serial.print(teamIndex + 1);
  Serial.print(" decode: ");
  Serial.println(letters[teamIndex]);

  flashMorse(morseCode[teamIndex]);
}

void flashMorse(const char *code) {
  for (int i = 0; code[i] != '\0'; i++) {
    if (code[i] == '.') {
      digitalWrite(LED_PIN, HIGH);
      delay(1000);  // Short flash for dot
    } else if (code[i] == '-') {
      digitalWrite(LED_PIN, HIGH);
      delay(5000);  // Long flash for dash
    }
    digitalWrite(LED_PIN, LOW);
    delay(1000);  // Short gap between symbols
  }
  delay(10000);  // Gap before next letter
}