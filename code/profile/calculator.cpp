#include "global.h"

// i use a 5 bit integer to track states and the 0b means its binary
uint8_t states = 0b00000;

uint8_t currNum = 0b000000;


static int selected {1};

bool readState(int pin) {
  if (digitalRead(pin) == LOW) {
    return false;
  } else {
    return true;
  }
}

/*BINARY ADDER!!!
I used my turing complete experience and locked in. */


void fullAdder(bool num1, bool num2, bool prevcarry, bool& carry, bool& sum) {
  /* This checks first if all 3 are on, then it checks if any 2 are on by checking
  if its num1 and num2 or prevcarry and either num1 or num2 are on. */

  // this checks to see if its odd and odd results always have a sum
  sum = num1 ^ num2 ^ prevcarry;

  // if this is true, at least 2 are on so its a carry
  carry = (num1 && num2) || (prevcarry && (num1 ^ num2));

}

uint8_t staggeredAdder(uint8_t num1, uint8_t num2) {
  bool prevCarry = 0;
  uint8_t finalNum = 0b000000;
  for (int count = 0; count < 6;count++) {
    bool currSum = 0;

    bool bool1 = (num1 & (1 << count)) != 0; // same logic i use for the checker
    bool bool2 = (num2 & (1 << count)) != 0;

    fullAdder(bool1,bool2,prevCarry,prevCarry,currSum);
    // if false nothing happens
    finalNum = finalNum | (currSum << count);
  }
  return finalNum;

}


/*
I used bitwise operators. For checking if it's on, i can compare just in the position where
I want to the full thing. so like 01 and 10 will be 0 since they share no common bits, so it must not be on. 
but 01 and 11 isn't zero, so the first 1 is on. For here, if the LEDs were 01011, to check if the second 1 is
on, i would and it with 00010 to check.

For turnOn, I have it so that states ors itself with the default. This keeps all bits that have changed to 1 (submissive)
so that any new positive changes are kept. For example, 10001 or 00100 is 10101, because it keeps every 1 in both numbers

for turnOff, I and it with the reverse of itself minus the bit I want to turn off. First, i bring a bit to the place I don't want
and flip it, so 01000 becomes 10111. Then, I and them. 11001 and 10111 keeps the first and last 1, since they're 1s in both, and removes
the unwanted 1 in slot 4 since only 1 is 1.
*/

bool isOn(int x) {return (states & (1 << x)) != 0;}

void turnOn(int x) {
  digitalWrite(leds[x],HIGH);
  states = (states | (1 << x));
}

void turnOff(int x) {
  digitalWrite(leds[x],LOW);
  states &= ~(1 << x); 
}

void plus() {
  for (int led : leds) {
    digitalWrite(led,LOW);
  }
  printf("states,currNum= %i,%i\n",states,currNum);
  currNum = staggeredAdder(states,currNum);
  // resets states to zero
  states = 0b00000;
  printf("Currnum post = %i\n",currNum);
}

void equals() {
  //adds the final thing
  plus();
  printf("Currnum in equals: %i\n",currNum);
  // checks if its over 32 bits by masking it with 0s with a val of 32 and a 1 with a val of 64 
  if ((currNum & 0b100000) != 0) {
    digitalWrite(dangerLedPin,HIGH);
    Serial.printf("dangerOn, %i",currNum);
    return;
  }
  states = currNum;
  Serial.printf("States,currnum = %i, %i\n",states,currNum);

  for (int x = 0; x < 5; x++) {
    // checks if it should be on, and if it should, turns it on
    if (isOn(x)) {
      digitalWrite(leds[x],HIGH);
    }
  }

}

void box(int16_t x, int16_t y) {
  display.drawRect(x,y,7,9,SSD1306_WHITE);
}


void buildScreen() {
  display.clearDisplay();

  display.setTextSize(2);
  proccessText("Binary Add",0);
  display.setTextSize(1);
  proccessText("It's in binary, red \nturns on if overflow",20);

  display.setCursor(6,50);
  display.println("X");
  display.setCursor(18,50);
  display.println(isOn(3));
  display.setCursor(30,50);
  display.println(isOn(2));
  display.setCursor(42,50);
  display.println(isOn(1));
  display.setCursor(54,50);
  display.println(isOn(0));

  display.setCursor(66,50);
  display.println("+");

  display.setCursor(78,50);
  display.println("=");

  display.setCursor(90,50);
  display.println("return");
  

  if (selected < 7) {
    box(((selected) * 12) +5,49);
  } else {
    display.drawRect(89,49,38,8,SSD1306_WHITE);
  }

  display.display();
}

void calculator() {
  selected = 1;
  buildScreen();
  while (1) {

    const int lState = digitalRead(lButtonPin);
    const int rState = digitalRead(rButtonPin);
    const int confState = digitalRead(confButtonPin);

    if (lState == LOW) {
        selected--;
      if (selected == 0) {
        selected = 7;
      }
      buildScreen();
    } else if (rState == LOW) {
      selected++;
      if (selected == 8) {
        selected = 1;
      }
      buildScreen();
        
    } else if (confState == LOW) {
        if (selected == 7) {
          states = 0b00000;
          currNum = 0b000000;
          for (int led : leds) {
            digitalWrite(led,LOW);
          }
          digitalWrite(dangerLedPin,LOW);
          return;
      } else if (selected == 6) {
        equals();
      } else if (selected == 5) {
        plus();

      } else {
        if (isOn(4 - selected)) {
          turnOff(4 - selected);
        } else {
          turnOn(4 - selected);
        }
      }
      buildScreen();
    }
    delay(250);
  }

}