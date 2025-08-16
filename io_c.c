#include "io_c.h"
#include "io_a.h"
#include "mem.h"

/* The I/O ports */
#define FB_COMMAND_PORT 0x3D4
#define FB_DATA_PORT 0x3D5

/* The I/O port commands */
#define FB_HIGH_BYTE_COMMAND 14
#define FB_LOW_BYTE_COMMAND 15

#define ROWS 25
#define COLS 80
#define FB_NEAR_SIZE 3840

int fb_write(char *buf, unsigned int len) {
  static int cur_row = 0;
  static int cur_col = 0;

  unsigned short pos;
  for (unsigned int i = 0; i < len; i++) {
    char cur_char = buf[i];
    if (cur_char == '\n') {
      cur_col = 0;
      cur_row++;
      continue;
    };
    if (cur_col >= COLS) {
      cur_col = 0;
      cur_row++;
    };
    if (cur_row >= ROWS) {
      shift_up();
      cur_row--;
    }
    pos = cur_row * COLS + cur_col;
    fb_write_cell(pos * 2, cur_char, FB_RED, FB_BLACK);
    cur_col++;
  }
  if (pos) {
    fb_move_cursor(pos + 1);
  }
  return 1;
}

/** fb_move_cursor:
 *  Moves the cursor of the framebuffer to the given position
 *
 *  @param pos The new position of the cursor
 */
void fb_move_cursor(unsigned short pos) {
  outb(FB_COMMAND_PORT, FB_HIGH_BYTE_COMMAND);
  outb(FB_DATA_PORT, ((pos >> 8) & 0x00FF));
  outb(FB_COMMAND_PORT, FB_LOW_BYTE_COMMAND);
  outb(FB_DATA_PORT, pos & 0x00FF);
}

/** fb_write_cell
 * Writes the provided char to the cell in the framebuffer
 *
 * @param i which cell in the buffer to write to
 * @param c char to write to cell
 * @param fg foreground color
 * @param bg background color
 */
char *fb = (char *)0x000B8000;
void fb_write_cell(unsigned int i, char c, unsigned char fg, unsigned char bg) {
  fb[i] = c;
  fb[i + 1] = ((fg & 0x0F) << 4) | (bg & 0x0F);
}

char *fb_line1 = (char *)0x000B80A0;
void shift_up() {
  memmove(fb_line1, fb, FB_NEAR_SIZE);
  clear_last_row();
}

char *fb_line24 = (char *)0x000B8F00;
void clear_last_row() {
  for (unsigned short i = (ROWS - 1) * COLS; i < COLS; i++)
    fb_write_cell(i, ' ', FB_BLACK, FB_BLACK);
}

#define SERIAL_COM1_BASE 0x3F8 /* COM1 base port */
#define SERIAL_DATA_PORT(base) (base)
#define SERIAL_FIFO_COMMAND_PORT(base) (base + 2)
#define SERIAL_LINE_COMMAND_PORT(base) (base + 3)
#define SERIAL_MODEM_COMMAND_PORT(base) (base + 4)
#define SERIAL_LINE_STATUS_PORT(base) (base + 5)

#define SERIAL_LINE_ENABLE_DLAB 0x80

void serial_configure_com1() {
  serial_configure_baud_rate(SERIAL_COM1_BASE, 2);
  serial_configure_line(SERIAL_COM1_BASE);
  serial_configure_fifo(SERIAL_COM1_BASE);
  serial_configure_modem(SERIAL_COM1_BASE);
}

void serial_configure_baud_rate(unsigned short com, unsigned short divisor) {
  outb(SERIAL_LINE_COMMAND_PORT(com), SERIAL_LINE_ENABLE_DLAB);
  outb(SERIAL_DATA_PORT(com), (divisor >> 8) & 0x00FF);
  outb(SERIAL_DATA_PORT(com), divisor & 0x00FF);
}
void serial_configure_line(unsigned short com) {
  outb(SERIAL_LINE_COMMAND_PORT(com), 0x03);
}

void serial_configure_fifo(unsigned short com) {
  outb(SERIAL_FIFO_COMMAND_PORT(com), 0x03);
}

void serial_configure_modem(unsigned short com) {
  outb(SERIAL_MODEM_COMMAND_PORT(com), 0x03);
}

int serial_is_transmit_fifo_empty(unsigned int com) {
  return inb(SERIAL_LINE_STATUS_PORT(com)) & 0x20;
}

void serial_write(char *buf, unsigned int len) {
  for (unsigned int i = 0; i < len; i++) {
    while (!serial_is_transmit_fifo_empty(SERIAL_COM1_BASE)) {
    }
    outb(SERIAL_DATA_PORT(SERIAL_COM1_BASE), buf[i]);
  }
}

char *get_level_str(log_level lvl) {
  switch (lvl) {
  case DEBUG:
    return "DEBUG ";
  case INFO:
    return "INFO  ";
  case ERROR:
    return "ERROR ";
  default:
    return "";
  }
}

void fprint(char *buf, unsigned int len, output out, log_level lvl) {
  char *lvl_str = get_level_str(lvl);

  if (out == COM1) {
    if (lvl != NIL)
      serial_write(lvl_str, 6);
    serial_write(buf, len);
  }
  if (out == FB) {
    if (lvl != NIL)
      fb_write(lvl_str, 6);
    fb_write(buf, len);
  }
}
