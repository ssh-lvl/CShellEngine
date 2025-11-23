#include "Input.h"

//// namespace Input

// Terminal magic
void Input___setInputMode(const bool raw_input, const bool wait_for_enter) {
	struct termios ttystate_;
	tcgetattr(STDIN_FILENO, &ttystate_);

	if (!wait_for_enter) {
		ttystate_.c_lflag &= ~(ICANON | ECHO);
		ttystate_.c_cc[VMIN] = raw_input ? 0 : 1;
		ttystate_.c_cc[VTIME] = 0;
	} else {
		ttystate_.c_lflag |= ICANON | ECHO;
		ttystate_.c_cc[VMIN] = 1;
		ttystate_.c_cc[VTIME] = 0;
	}
	tcsetattr(STDIN_FILENO, TCSANOW, &ttystate_);

	int flags_ = fcntl(STDIN_FILENO, F_GETFL, 0);
	if (raw_input) flags_ |= O_NONBLOCK;
	else flags_ &= ~O_NONBLOCK;
	fcntl(STDIN_FILENO, F_SETFL, flags_);
}

// Attempts to return key pressed (raw int)
int Input___getKey() {
	unsigned char c_;
	ssize_t n_ = read(STDIN_FILENO, &c_, 1);
	if (n_ == 1) {
		return (int)c_;
	}
	return -1;
}

// Like getKey but it returns if the specified key is pressed
bool Input___isKeyPressed(unsigned char key) {
	return (Input___getKey() == key);
}

////