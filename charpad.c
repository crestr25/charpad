#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <termios.h>
#include <unistd.h>

// struct to store original terminal attributes
struct termios orig_termios;

void disableRawMode(void) { tcsetattr(STDIN_FILENO, TCSAFLUSH, &orig_termios); }

void enableRawMode(void) {
  // read current terminal attributes to global struct termios
  tcgetattr(STDIN_FILENO, &orig_termios);
  // register function to be called once the program exists
  atexit(disableRawMode);

  // create copy to modify
  struct termios raw = orig_termios;
  // ECHO is a bitflag causes each key to be printed to the terminal
  // the ~ECHO creates a mask (all ones minus the bit that marks the ECHO
  // position) the &= represents and AND which leaves all previous bits the same but the ECHO one
  // ICANON sets the canonical mode flag, we remove it.
  // ISIG sets the Signal SIGINT (ctrl-c), SIGTSTP (ctrl-z) flag, we remove it.
  // IXON sets the software control flow (ctrl chars) (ctrl-s | XON) stop data transmitted, (ctrl-q | XOFF) resumes
  // IEXTEN sets the waiting of a character (ctrl-v, ctrl-o) to be sent literally
  // ICRNL sets the carriage return (ctrl-m|enter) as new lines (ctrl-j)
  // OPOST sets the processing of \n as \n\r (new line and carriage return)
  raw.c_lflag &= ~(ECHO | ICANON | ISIG | IEXTEN); // lflag (local flags) | iflags (input flags)
  raw.c_iflag &= ~(IXON | ICRNL | BRKINT | INPCK | ISTRIP); // the last three are legacy flags left for classic old raw mode
  raw.c_oflag &= ~(OPOST); // oflag (output flag)
  raw.c_cflag |= ~(CS8); // sets the character size to 8 bit per byte (default so it is probably redundant)

  // cc - control characters
  // VMIN and VTIME are indexes for the c_cc
  // VMIN - min number of bytes of input needed for read to return
  // VTIME - max amount of time to wait before read returns (tenths of a second)
  raw.c_cc[VMIN] = 0;
  raw.c_cc[VTIME] = 1;


  // set terminal attributes from struct termios
  // TCSAFLUSH specifies when to apply the change
  // (waits for all pending output to be written to terminal)
  tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw);
}

int main(void) {
  // raw mode allows input to be read character by character
  // default mode in terminal is canonical mode which means buffer line until a
  // delimiter is reached (enter or newline)
  enableRawMode();
  int res;
  while (1) {
    char c = '\0';
    // read waits indefinitely by default, can be modified, it read timesout it returns 0 instead of the number of bytes read.
    res = read(STDIN_FILENO, &c, 1);
    printf("Bytes read: %d\r\n", res);
    if (iscntrl(c)) { // ask if char is a control character (ASCII 0-31 & 127)
      // also arrow keys, and page up, down, ... input 3/4 bytes (27 plus
      // other), that 27 means an escape sequence.
      // ctrl-A (maps 1), ctrl-B (maps 2), so on.....
      printf("ctrl char: %d -> %c\r\n", c, c);
    } else {
      printf("%d -> %c\r\n", c, c);
    }

    if (c == 'q') break;
  };
  return 0;
}
