#pragma once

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
 */
void openLock();

/**
 * @brief Close the lock of the door
 * 
 * Performs the logic required to close a lock
 */
void closeLock();
