#include "door_lock.h"

void openLock(volatile DoorLockState *doorLockState)
{
  // toggle solenoid lock open
  digitalWrite(DOOR_LOCK_PIN, 1);

  // set doorLockState to open
  *doorLockState = DoorLockState::Open;
}

void closeLock(volatile DoorLockState *doorLockState)
{
  // toggle solenoid lock close
  digitalWrite(DOOR_LOCK_PIN, 0);

  // set doorLockState to closed
  *doorLockState = DoorLockState::Closed;
}