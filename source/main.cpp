#include "headers.hpp"
#include "boot_mark.hpp"

// DEBUG: runs before the other global constructors
__attribute__((constructor(101))) static void boot_mark_early_ctor() { boot_mark("---- ctor101: process started, before global constructors"); }

int main() {
	boot_mark("main: start (global constructors finished)");
	Menu_init();
	boot_mark("main: Menu_init finished");

	// Main loop
	while (aptMainLoop()) {
		if (!Menu_main()) {
			break;
		}
	}

	Menu_exit();
	return 0;
}
