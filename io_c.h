#ifndef INCLUDE_IO_H
#define INCLUDE_IO_H

#define FB_BLACK 0
#define FB_BLUE 1
#define FB_GREEN 2
#define FB_CYAN 3
#define FB_RED 4
#define FB_MAGENTA 5
#define FB_BROWN 6
#define FB_LIGHT_GREY 7
#define FB_DARK_GREY 8
#define FB_LIGHT_BLUE 9
#define FB_LIGHT_GREEN 10
#define FB_LIGHT_CYAN 11
#define FB_LIGHT_RED 12
#define FB_LIGHT_MAGENTA 13
#define FB_LIGHT_YELLOW 14 // aka Yellow
#define FB_WHITE 15

typedef enum { COM1, FB } output;
typedef enum { DEBUG, INFO, ERROR, NIL } log_level;

int fb_write(char *buf, unsigned int len);
void fb_write_cell(unsigned int i, char c, unsigned char fg, unsigned char bg);
void fb_move_cursor(unsigned short pos);
void shift_up();
void clear_last_row();
void serial_configure_com1();
void serial_configure_baud_rate(unsigned short com, unsigned short divisor);
void serial_configure_line(unsigned short com);
void serial_configure_fifo(unsigned short com);
void serial_configure_modem(unsigned short com);
int serial_is_transmit_fifo_empty(unsigned int com);
void serial_write(char *buf, unsigned int len);
void fprint(char *buf, unsigned int len, output out, log_level lvl);

#endif /* INCLUDE_IO_H */
