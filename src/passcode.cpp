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