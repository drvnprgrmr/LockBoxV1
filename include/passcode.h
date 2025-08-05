#pragma once
#include <Arduino.h>
#include <stdio.h>


constexpr byte KEYPAD_ROWS = 4; // four rows
constexpr byte KEYPAD_COLS = 4; // four columns
// constexpr char ENTER_KEY = '#';

constexpr byte MAX_INVALID_INPUT_ATTEMPTS = 3; // maximum number of wrong attempts befor setting the lock to cooldown

// passcode length
constexpr byte PASSCODE_LENGTH = 4;

// create secret pin
constexpr char secretPasscode[PASSCODE_LENGTH]{'1', '2', '3', '4'};

/**
 * @brief Checks if the input passcode is valid
 *
 * This function takes a reference to the inputPasscode
 * array and validates it against the secretPasscode array.
 *
 * @param inputPasscode reference to the original inputPasscode variable
 * @return a boolean indicating weather the passcode is valid or false
 */
bool checkInputPasscode(char (&inputPasscode)[PASSCODE_LENGTH]);

/**
 * @brief Displays the user inputted passcode.
 *
 * Prints out the current state of the user inputted passcode to the Serial monitor for debugging and any other screen
 *
 * @param inputPasscodeLength the current length of the passcode
 */
void displayInputPasscode(char (&inputPasscode)[PASSCODE_LENGTH], byte &inputPasscodeLength);

class Passcode
{
public:
  Passcode(byte length, char *secret);

  void appendInputChar(char inputChar);
  void popInputChar();

  const char* getInput();
  void verifyInput();
  void printInput();

private:
  char *secret;
  char *input;
};