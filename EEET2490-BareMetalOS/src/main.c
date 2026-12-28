#include "uart.h"
#include "framebf.h"
#include "cli.h"
#include "game.h"


void main()
{
    // Set up serial console
	uart_init();

	// Initialize frame buffer
	framebf_init();

	// Print welcome message
	print_welcome();

    // Run CLI (type "game" to play game)
    while(1) {
    	cli();
    }
}




