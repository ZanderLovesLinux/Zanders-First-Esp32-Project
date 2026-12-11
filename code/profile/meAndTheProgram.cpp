#include "global.h"


/* Highkey, I needed to google some stuff for this, but I get how it works.
It creates 2 16 bit ints x1 and y1 and 2 unsigned 16 bits (which means that they
go from 0 to 2^16 instead of -2^15 - 2^15). Rounding to a byte is actually more efficient here.
getTextBounds is a built in function that gets the text bounds (length, width). I pass the text,
0 and 0 to get raw coords, and the memory adresses of the 4 variables that I want to change. The
function automatically updates the memory adresses in the stack, and then I set the cursor to the
right x coordinate and the y coordinate inputted. */

// Also, there's a built in String instead of std::string
void proccessText(String text,int y) {
  int16_t x1, y1;
  uint16_t width, height;
  display.getTextBounds(text, 0, 0, &x1, &y1, &width, &height);
  display.setCursor((128 - width) / 2, y);
  display.println(text);
}


void mainScreen() {
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);  
  
  display.setTextSize(3);
  proccessText("Zander",0);

  display.setTextSize(1);
  proccessText("the best engineer oat",30);

  display.drawRect(0,44,40,20,SSD1306_WHITE);
  display.setCursor(20, 51);
  display.println("me");

  display.drawLine(5,54,12,54, SSD1306_WHITE);
  display.drawLine(5,54,10,49, SSD1306_WHITE);
  display.drawLine(5,54,10,59, SSD1306_WHITE);

  display.drawRect(65,44,63,20,SSD1306_WHITE);

  display.drawLine(125,54,118,54, SSD1306_WHITE);
  display.drawLine(120,49,125,54, SSD1306_WHITE);
  display.drawLine(120,59,125,54, SSD1306_WHITE);

  display.setTextSize(1);
  display.setCursor(70,51);
  display.println("JR eng.");
  
  
  display.display();

}

void aboutMe() {
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);  

  display.setTextSize(2);
  proccessText("About Me",0);

  display.setCursor(0,20);
  display.setTextSize(1);
  display.println("I am an aspiring engineer currently learning engineering and computer science at Jackson-Reed high school");

  display.display();
}

void jrEng() {
  display.clearDisplay();
  display.setTextSize(3);
  proccessText("JR Eng",0);
  display.setTextSize(1);

  display.println("The Jackson-reed engineering is really amazing. The program is very well funded and the teachers are great");
  display.display();
}

void jrEng2() {
  display.clearDisplay();
  display.setTextSize(3);
  proccessText("pt 2",0);
  display.setTextSize(1);

  display.println("If you like stuff like legos, or have an\ninterest in building\nor creating, I highly reccomend it.");
  display.display();
}




void meAndProgram() {
  Serial.println("Meprgm Running");
  mainScreen();

  /*
  Okay, this was really confusing to me (because it was like 80 bajillion new concepts), but eventually I got it. 
  std::array is the best for this because it's a simple array that will never be changed, which helps maximize speed, which is very 
  neccesary on this device. void(*)() creates a pointer to a function, i could name it but i'll only refer to it by position so i don't. 
  On a short note, this is my first real pointer!!!! the parentheses are neccesary because otherwise it would look like a function that 
  returns a pointer that's void, and the second parentheses specify the input parameters (nothing). Luckily, they're all void and nothing. 
  the number is how many functions there are, the list is called screenList, and finally, i just add all of the functions, which are the screens. 
  I also declare screenNum so that i can change it easily everywhere
  */
  constexpr int screenNum {4};
  constexpr std::array<void(*)(),screenNum> screenList = {
    aboutMe,
    mainScreen,
    jrEng,
    jrEng2
  };
  // needs to be changed later, so not constant
  int whichScreen = 1;

  while (1) {
    const int lState = digitalRead(lButtonPin);
    const int rState = digitalRead(rButtonPin);
    const int retState = digitalRead(confButtonPin);

    if (lState == LOW) {
      Serial.println("debug: left press registered");
      whichScreen--;
      if (whichScreen == -1) {
        whichScreen = 1;
      }
      screenList[whichScreen]();
      Serial.printf("Debug: %i whichScreen\n",whichScreen);
    } else if (rState == LOW) {
      Serial.println("debug: right press registered");
      whichScreen++;
      if (whichScreen == screenNum) {
        whichScreen = 1;
      }
      screenList[whichScreen]();
      Serial.printf("Debug: %i whichScreen\n",whichScreen);
    } else if (retState == LOW) {
      return;
    }

    
    delay(250);
  }

}