//Screen Size
#define SCREEN_WIDTH    800
#define SCREEN_HEIGHT   600

void framebf_init();
void drawPixelARGB32(int x, int y, unsigned int attr);
void drawRect(int x1, int y1, int x2, int y2, unsigned int attr, int fill);
void drawImage(int x1, int y1, const unsigned int img[], int width, int height);
void clearscreen();

void drawChar(unsigned char ch, int x, int y, unsigned int attr, int zoom);
void drawString(int x, int y, char *s, unsigned int attr, int zoom);

void drawCircle(int x0, int y0, int radius, unsigned int attr, int fill);
void drawLine(int x1, int y1, int x2, int y2, unsigned int attr);
void moveRect(int oldx, int oldy, int width, int height, int shiftx, int shifty);
void wait_msec(unsigned int n);
void set_wait_timer(int set, unsigned int msVal);
