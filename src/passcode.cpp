#include "passcode.h"

bool checkInputPasscode(char (&inputPasscode)[PASSCODE_LENGTH])
{
  for (int i = 0; i < PASSCODE_LENGTH; i++)
  {
    if (inputPasscode[i] != secretPasscode[i])
      return false;
  }
  return true;
};

void displayInputPasscode(char (&inputPasscode)[PASSCODE_LENGTH], byte &inputPasscodeLength)
{
  Serial.print(inputPasscodeLength);
  Serial.print("input: ");
  for (int i = 0; i < inputPasscodeLength; i++)
    Serial.print(inputPasscode[inputPasscodeLength]);

  Serial.println();
};