#include "lib/colors/colors.h"
#include <cstdlib>
#include <csignal>

void bailout() {
	set_mouse_mode(false);
	set_raw_mode(false);
	clearscreen();
}
void interrupt_handler(int x) {
	std::exit(0);
}

int main()
{
	atexit(bailout);
	signal(SIGINT,interrupt_handler);

	const auto [ROWS,COLS] = get_terminal_size();

	set_raw_mode(true);

	while (true) {
		int c = quick_read();
		if (c == 'q') break;
		if (c == ERR) usleep(10'000);
		else std::cout << c << std::endl;
	}
}
