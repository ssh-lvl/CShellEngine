#pragma once
#ifndef CSHELL_INPUT_H
#define CSHELL_INPUT_H

#include "Core.h"
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

//// namespace Input

void Input___setInputMode(const bool raw_input, const bool wait_for_enter); // Terminal magic
int Input___getKey(); // Attempts to return key pressed (raw int)
bool Input___isKeyPressed(unsigned char k_); // Like getKey but it returns if the specified key is pressed

////

#endif