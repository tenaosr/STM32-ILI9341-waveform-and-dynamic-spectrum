#include "stm32f407xx.h"
#include "core_cm4.h"
#include <stdio.h>		// FILE, __stdin, __stdout
#include <rt_misc.h> 	// razne funkcije za redeficiciju
#include <rt_sys.h> 	// _sys_open, _sys_write itd.
#include <string.h> 	// strncmp i sl.


__asm(".global __use_no_semihosting");

#define FH_STDIN	0x8001
#define FH_STDOUT	0x8002
#define FH_STDERR	0x8003


FILEHANDLE _sys_open(const char *, int);
int _sys_istty(FILEHANDLE);
int _sys_write(FILEHANDLE, const unsigned char *, unsigned, int);
void _ttywrch(int);
void _sys_exit(int);
int _sys_close(FILEHANDLE);

extern void sendchar_USART1(int);


FILEHANDLE _sys_open(const char *name, int openmode) {
	(void)openmode;
	if (!strncmp(name, ":STDIN", 6)) {
		return(FH_STDIN);
	} else if (!strncmp(name, ":STDOUT", 7)) {
		return FH_STDOUT;
	} else if (!strncmp(name, ":STDERR", 7)) {
		return FH_STDERR;
	} else {
		return -1;
	}
}

int _sys_istty(FILEHANDLE fh) {
	if (fh == FH_STDIN) {
		return 1;
	} else if (fh == FH_STDOUT) {
		return 1;
	} else if (fh == FH_STDERR) {
		return 1;
	} else {
		return -1;
	}
}

int _sys_write(FILEHANDLE fh, const unsigned char * buf, unsigned len, int mode) {
	(void)mode;
	if (fh == FH_STDOUT) {
		while (len != 0) {
			sendchar_USART1(*buf);
			buf++;
			len--;
		}
		return 0;
	} else {
		return -1;
	}
}

void _ttywrch(int ch) {
	sendchar_USART1(ch);
}

void __attribute__((noreturn)) _sys_exit(int return_code){
	(void)return_code;
	while(1);
}

int _sys_close(FILEHANDLE fh) {
	// 0 ako je zatvaranje bilo uspjesno
	// /= 0 ako je bilo neuspjesno
	if (fh == FH_STDERR || fh == FH_STDIN || fh == FH_STDOUT) {
		return 0;
	} else {
		return -1;
	}
}
