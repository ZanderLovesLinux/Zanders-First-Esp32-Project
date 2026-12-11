#include "global.h"

static int selected{ 0 };
Adafruit_SSD1306 display(128, 64, &Wire, -1);

// took me a while to figure this stuff out, what it means is in meAndTheProgram.cpp
constexpr int prgmNum{ 2 };
constexpr std::array<void (*)(), prgmNum> prgmList = {
  meAndProgram,
  calculator
};

constexpr std::array<const char*, prgmNum> namesList = {
  "Me and the program",
  "Calculator"
};


void setup() {

  Serial.begin(115200);
  Wire.begin(25, 26);

  //sets the leds to output
  for (int p : leds) {pinMode(p, OUTPUT);}
  pinMode(dangerLedPin,OUTPUT);

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("SSD1306 init failed");
    // prevents crashing
    for (;;)
      ;
  }
  display.setTextSize(2);
  display.setTextColor(SSD1306_WHITE);
  display.clearDisplay();

  // the pins have built in resistors and this turns that on
  pinMode(lButtonPin, INPUT_PULLUP);
  pinMode(rButtonPin, INPUT_PULLUP);
  pinMode(confButtonPin, INPUT_PULLUP);

  buildMainScreen();
  display.display();
}

void loop() {
  //only updates screen if something has changed
  const int lState = digitalRead(lButtonPin);
  const int rState = digitalRead(rButtonPin);
  int confState = digitalRead(confButtonPin);
  if (lState == LOW) {
    selected--;
    if (selected == -1) {
      selected = prgmNum - 1;
    }
    buildMainScreen();
    display.display();
  } else if (rState == LOW) {
    selected++;
    if (selected == prgmNum) {
      selected = 0;
    }
    buildMainScreen();
    display.display();
  } else if (confState == LOW) {
    while (confState == LOW) {
      confState = digitalRead(confButtonPin);
      delay(100);
    }
    display.clearDisplay();
    prgmList[selected]();
    buildMainScreen();
    display.display();
    Serial.printf("Debug: running prgm %i\n",selected);
  }

  delay(250);
}



void buildMainScreen() {
  display.clearDisplay();
  display.setTextSize(2);
  proccessText("Project", 0);
  display.setTextSize(1);
  proccessText("Select one", 15);


  display.setTextSize(1);
  proccessText(namesList[0], 30);
  proccessText(namesList[1], 40);

  // draw a box around selected
  int16_t x1, y1;
  uint16_t width, height;

  if (selected == 0) {
    display.getTextBounds(namesList[selected], 10, 30, &x1, &y1, &width, &height);
  } else if (selected == 1) {
    display.getTextBounds(namesList[selected], 34, 40, &x1, &y1, &width, &height);
  }

  display.drawRect(x1, y1, width, height, SSD1306_WHITE);
}