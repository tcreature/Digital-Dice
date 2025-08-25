#include <LiquidCrystal.h>

// initialize the library by associating any needed LCD interface pin
// with the arduino pin number it is connected to
const int rs = 12, en = 11, d4 = 5, d5 = 4, d6 = 3, d7 = 2;
LiquidCrystal lcd(rs, en, d4, d5, d6, d7);

// digital pin 6 for dice type button
const int dice_type_pin = 6;
boolean dice_type_button_pressed = false;
// digital pin 11 for the number of dice button
const int dice_number_pin = 10;
boolean dice_number_button_pressed = false;
const int dice_number_max = 8; // temporary, for testing

// pins for the three tilt switches
const int tilt_pin1 = 7;
const int tilt_pin2 = 8;
const int tilt_pin3 = 9;
int num_transitions = 0; // the current number of state transitions that have occurred
                    // on any of the tilt pins.
                    // gets reset regularly
const int transition_threshold = 125; // the number of transitions that must occur before we 
                                      // execute a roll.
                         
// variables to keep track of the state of the tilt pins
boolean tilt_pin1_previous_state;
boolean tilt_pin2_previous_state;
boolean tilt_pin3_previous_state;

// constants to represent dice types
const int D2 = 0, D4 = 1, D6 = 2, D8 = 3, D10 = 4, D12 = 5, D20 = 6, D100 = 7;

// global variable to keep track of current dice type
int current_dice_type = D2;
// global variable to keep track of number of dice
int current_dice_number = 1;
// global variable to track the time in milliseconds since the program has started
unsigned long current_time = 0;
unsigned long previous_transition_time;
const unsigned long transition_reset_threshold = 1000; // number of milliseconds that must pass
                                                      // between tilt pin transitions before
                                                      // we reset num_transitions.


void print_current_dice_type() {
  switch(current_dice_type) {
  case D2:
    lcd.print("D2");
    break;
  case D4:
    lcd.print("D4");
    break;
  case D6:
    lcd.print("D6");
    break;
  case D8:
    lcd.print("D8");
    break;
  case D10:
    lcd.print("D10");
    break;
  case D12:
    lcd.print("D12");
    break;
  case D20:
    lcd.print("D20");
    break;
  case D100:
    lcd.print("D100");
    break;
  } 
}

// get a random number based on the current dice type
int roll() {
  switch(current_dice_type) {
  case D2:
    return random(2) + 1;
    break;
  case D4:
    return random(4) + 1;
    break;
  case D6:
    return random(6) + 1;
    break;
  case D8:
    return random(8) + 1;
    break;
  case D10:
    return random(10);
    break;
  case D12:
    return random(12) + 1;
    break;
  case D20:
    return random(20) + 1;
    break;
  case D100:
    return random(100) + 1;
    break;
  }
}

void increment_current_dice_type() {
  if(current_dice_type == D100) {
    current_dice_type = D2;
  } else {
    current_dice_type++;
  }
}

void increment_current_dice_number() {
  if(current_dice_number == dice_number_max) {
    current_dice_number = 1;
  } else {
    current_dice_number++;
  }
}

void check_tilt_pins() {
  boolean tilt_pin1_state = digitalRead(tilt_pin1);
  boolean tilt_pin2_state = digitalRead(tilt_pin2);
  boolean tilt_pin3_state = digitalRead(tilt_pin3);
  
  if(tilt_pin1_state != tilt_pin1_previous_state) {
     // if the state of pin1 has changed since we last read it,
     // update the state
     tilt_pin1_previous_state = !tilt_pin1_previous_state;
     num_transitions++;
     previous_transition_time = millis();
  }
  if(tilt_pin2_state != tilt_pin2_previous_state) {
     // if the state of pin2 has changed since we last read it
     tilt_pin2_previous_state = !tilt_pin2_previous_state;
     num_transitions++;
     previous_transition_time = millis();
  }
  if(tilt_pin3_state != tilt_pin3_previous_state) {
     // if the state of pin3 has changed since we last read it
     tilt_pin3_previous_state = !tilt_pin3_previous_state;
     num_transitions++;
     previous_transition_time = millis();
  }
  
}

void setup() {
  // set up the LCD's number of columns and rows:
  lcd.begin(16, 2);
  
  // set digital mode toggle button as input
  pinMode(dice_type_pin, INPUT);
  // set tilt pins as input
  pinMode(tilt_pin1, INPUT);
  pinMode(tilt_pin2, INPUT);
  pinMode(tilt_pin3, INPUT);
  
  // initialize tilt pin state variables
  tilt_pin1_previous_state = digitalRead(tilt_pin1);
  tilt_pin2_previous_state = digitalRead(tilt_pin2);
  tilt_pin3_previous_state = digitalRead(tilt_pin3);
  
  // seed the random number generator with random noise from
  // analog pin 0
  randomSeed(analogRead(0));
  Serial.begin(9600);
}

void loop() {
  // update current time
  current_time = millis();
  
  // check the status of the dice type button
  if(!dice_type_button_pressed) {
    // if it's not currently pressed, check the pin
    if(digitalRead(dice_type_pin)) {
      dice_type_button_pressed = true;
      lcd.clear();
      increment_current_dice_type();
    }
  } else {
    // if it is pressed, check to see if it's been released
    if(!digitalRead(dice_type_pin)) {
      dice_type_button_pressed = false;
    }
  }
  
  // check the status of the dice number button
  if(!dice_number_button_pressed) {
    // if it's not currently pressed, check the pin
    if(digitalRead(dice_number_pin)) {
      dice_number_button_pressed = true;
      lcd.clear();
      increment_current_dice_number();
    }
  } else {
    // if it is pressed, check to see if it's been released
    if(!digitalRead(dice_number_pin)) {
      dice_number_button_pressed = false;
    }
  }
  
  // check how much time has passed since the last transition on
  // any of the tilt pins. If it's passed a certain threshold,
  // reset the number of transitions.
  if(current_time - previous_transition_time > transition_reset_threshold) {
    num_transitions = 0;
  }
  
  // check the status of the tilt pins
  check_tilt_pins();
  if(num_transitions > transition_threshold) {
     num_transitions = 0;
     lcd.setCursor(0,0);
     // clear
     lcd.print("                ");
     lcd.setCursor(0,1);
     lcd.print("           ");
     lcd.setCursor(0,0);
     int characterPos = 0;
     for(int i = 0; i < current_dice_number; i++) {
        int rolll = roll();
        if(rolll <= 9) {
          characterPos += 1;
        } else if(rolll >= 10 && rolll <= 99) {
          characterPos += 2;
        } else {
          characterPos += 3;
        }
        
        if(characterPos > 16) {
          lcd.setCursor(0,1);
          characterPos = 0;
        }
        
        lcd.print(rolll);
        lcd.print(" ");
        characterPos++;
     }
  }
  
  lcd.setCursor(11,1);
  lcd.print(current_dice_number);
  print_current_dice_type();
  //delay(1);
  Serial.println(num_transitions);
  
}
