#pragma once
#include <Arduino.h>

/**
 * linked to the state of the door (if it's open or closed)
 * It should be high when the door is open and low when closed (can be reversed later)
 */
constexpr byte DOOR_STATE_PIN = 2;
constexpr byte DOOR_LOCK_PIN = 5; // for controlling the door's lock

/**
 * @brief The state of the door's lock
 */
enum class DoorLockState
{
  Open,     // the door's lock is open and the door is insecure
  Closed,   // the door's lock is closed and the door is secure
  Cooldown, // the door's lock is in a cooldown after too many inputs and is secure
};

/**
 * @brief Open the lock of the door
 *
 * Performs the logic required to open a lock
 *
 * @param doorLockState a pointer to the state of the door lock
 */
void openLock(DoorLockState *doorLockState);

/**
 * @brief Close the lock of the door
 *
 * Performs the logic required to close a lock
 *
 * @param doorLockState a pointer to the state of the door lock
 */
void closeLock(DoorLockState *doorLockState);
