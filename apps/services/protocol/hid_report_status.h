/* Status of the shared keyboard and mouse HID IN endpoint. */
#pragma once

#include <stdbool.h>

/* Called by the keyboard task before generating optional mouse macro traffic. */
bool hid_keyboard_in_idle(void);
