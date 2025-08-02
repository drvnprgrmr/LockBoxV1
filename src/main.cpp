#include "passcode.h"
#include "door_lock.h"
#include <Arduino.h>
#include <Keypad.h>

// store the user's inputted passcode
char inputPasscode[PASSCODE_LENGTH]{};
byte inputPasscodeLength = 0;

// store how many failed attempts the user has had
byte passcodeFailedAttempts = 0;

// store the state of the lock set to locked by default.
// it's volatile because of the ISR
DoorLockState doorLockState{DoorLockState::Closed};
// todo: you might need to actually close the lock upon initialization to have a predictable state

constexpr char keys[KEYPAD_ROWS][KEYPAD_COLS] = {
    {'1', '2', '3', 'A'},
    {'4', '5', '6', 'B'},
    {'7', '8', '9', 'C'},
    {'*', '0', '#', 'D'}};

byte rowPins[KEYPAD_ROWS] = {13, 12, 11, 10}; // connect to the row pinouts of the keypad
byte colPins[KEYPAD_COLS] = {9, 8, 7, 6};     // connect to the column pinouts of the keypad

// create keypad object
Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, KEYPAD_ROWS, KEYPAD_COLS);

void setup()
{
  Serial.begin(9600);
  while (!Serial)
    ; // Wait for Serial monitor

  // todo: reinitialize variables

  // set mode of door lock pin
  pinMode(DOOR_LOCK_PIN, OUTPUT);

  // set mode of door's state pin as input
  pinMode(DOOR_STATE_PIN, INPUT_PULLUP);

  // close the door lock when the door is closed
  attachInterrupt(digitalPinToInterrupt(DOOR_STATE_PIN), [](void) -> void
                  { closeLock(&doorLockState); }, FALLING);
}

void loop()
{
  // act based on the lock state
  switch (doorLockState)
  {
  // todo: create a library to store functions to handle these
  case DoorLockState::Open:
    // todo?: if lock isn't open, open it
    break;
  case DoorLockState::Closed:
    // todo?: close lock if it's open

    // get key pressed
    char key = keypad.getKey();

    // don't act if key wasn't pressed
    if (!key)
      break;

    // check if key is an input for the passcode
    if (key >= '0' && key <= '9')
    {
      // check if input passcode is not complete
      if (inputPasscodeLength != PASSCODE_LENGTH)
      {
        // add character to passcode and increase it's length
        inputPasscode[inputPasscodeLength++] = key;
        Serial.println(key);
      }

      // print passcode
      displayInputPasscode(inputPasscode, inputPasscodeLength);
    }

    // check if key is the "enter" key
    else if (key == '#')
    {
      if (inputPasscodeLength == PASSCODE_LENGTH)
      {
        bool isInputPasscodeValid = checkInputPasscode(inputPasscode);

        if (isInputPasscodeValid)
        {
          // open lock
          openLock(&doorLockState);
        }

        // check increase failed attempts at secret passcode
        else if (++passcodeFailedAttempts == MAX_INVALID_INPUT_ATTEMPTS)
        {
          // enter cool down mode
          doorLockState = DoorLockState::Cooldown;
        };

        // reset the length of the input passcode
        inputPasscodeLength = 0;
      }
      else
      {
        Serial.println("passcode incomplete");
      }
    }

    // check if key is the "clear" key
    else if (key == '*')
    {
      // check that the inputPasscode isn't empty
      if (inputPasscodeLength)
        // go back one character
        --inputPasscodeLength;
    }
    break;
  case DoorLockState::Cooldown:
    // todo: check if cooldown timeout is up and set the door state back to closed

    break;
  }

  // add a little delay after every loop
  delay(100);
}
