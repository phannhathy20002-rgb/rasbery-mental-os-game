#include "uart.h"
#include "framebf.h"
#include "data.h"
#include "cli.h"
#include "game.h"


/**
 * 	Command Line Interpreter (CLI)
 */
#define MAX_CMD_SIZE 256
#define MAX_PRINT_SIZE 256
#define OS_NAME "\033[31mMyBareOS> \033[32m"

int strcmp(char *a, char *b)
{
    while (*a && *a == *b) {
    	++a; ++b;
    }

    return (int)(*a) - (int)(*b);
}

void cli()
{
	playgame();
}

void print_welcome(){
	uart_puts("\033[31m \n");
	uart_puts(WELCOME);
	uart_puts("\033[0m \n\n");
}
