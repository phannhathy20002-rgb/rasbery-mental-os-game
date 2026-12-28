#include "mbox.h"
#include "uart.h"
#include "font.h"
#include "framebf.h"

//Use RGBA32 (32 bits for each pixel)
#define COLOR_DEPTH 32

//Pixel Order: BGR in memory order (little endian --> RGB in byte order)
#define PIXEL_ORDER 0


//Screen info
unsigned int width, height, pitch;

//Screen background color
unsigned int bgcolor;

/* Frame buffer address
 * (declare as pointer of unsigned char to access each byte) */
unsigned char *fb;


/**
 * Set screen resolution to 1024x768
 */
void framebf_init()
{
    mbox[0] = 35*4; // Length of message in bytes
    mbox[1] = MBOX_REQUEST;

    mbox[2] = MBOX_TAG_SETPHYWH; //Set physical width-height
    mbox[3] = 8; // Value size in bytes
    mbox[4] = 0; // REQUEST CODE = 0
    mbox[5] = SCREEN_WIDTH; // Value(width)
    mbox[6] = SCREEN_HEIGHT; // Value(height)

    mbox[7] = MBOX_TAG_SETVIRTWH; //Set virtual width-height
    mbox[8] = 8;
    mbox[9] = 0;
    mbox[10] = SCREEN_WIDTH;
    mbox[11] = SCREEN_HEIGHT;

    mbox[12] = MBOX_TAG_SETVIRTOFF; //Set virtual offset
    mbox[13] = 8;
    mbox[14] = 0;
    mbox[15] = 0; // x offset
    mbox[16] = 0; // y offset

    mbox[17] = MBOX_TAG_SETDEPTH; //Set color depth
    mbox[18] = 4;
    mbox[19] = 0;
    mbox[20] = COLOR_DEPTH; //Bits per pixel

    mbox[21] = MBOX_TAG_SETPXLORDR; //Set pixel order
    mbox[22] = 4;
    mbox[23] = 0;
    mbox[24] = PIXEL_ORDER;

    mbox[25] = MBOX_TAG_GETFB; //Get frame buffer
    mbox[26] = 8;
    mbox[27] = 0;
    mbox[28] = 16; //alignment in 16 bytes
    mbox[29] = 0;  //will return Frame Buffer size in bytes

    mbox[30] = MBOX_TAG_GETPITCH; //Get pitch
    mbox[31] = 4;
    mbox[32] = 0;
    mbox[33] = 0; //Will get pitch value here

    mbox[34] = MBOX_TAG_LAST;

    // Call Mailbox
    if (mbox_call(ADDR(mbox), MBOX_CH_PROP) //mailbox call is successful ?
    	&& mbox[20] == COLOR_DEPTH //got correct color depth ?
		&& mbox[24] == PIXEL_ORDER //got correct pixel order ?
		&& mbox[28] != 0 //got a valid address for frame buffer ?
		) {

    	/* Convert GPU address to ARM address (clear higher address bits)
    	 * Frame Buffer is located in RAM memory, which VideoCore MMU
    	 * maps it to bus address space starting at 0xC0000000.
    	 * Software accessing RAM directly use physical addresses
    	 * (based at 0x00000000)
    	*/
    	mbox[28] &= 0x3FFFFFFF;

        // Access frame buffer as 1 byte per each address
        fb = (unsigned char *)((unsigned long)mbox[28]);
        uart_puts("Got allocated Frame Buffer at RAM physical address: ");
        uart_hex(mbox[28]);
        uart_puts("\n");

        uart_puts("Frame Buffer Size (bytes): ");
        uart_dec(mbox[29]);
        uart_puts("\n");

        width = mbox[5];     	// Actual physical width
        height = mbox[6];     	// Actual physical height
        pitch = mbox[33];       // Number of bytes per line

    } else {
    	uart_puts("Unable to get a frame buffer with provided setting\n");
    }

    //Set background color to BLACK
     bgcolor = 0x00000000; //BLACK
}


void drawPixelARGB32(int x, int y, unsigned int attr)
{
	if (attr == -1 )
		attr = bgcolor; //draw with current background color;

	int offs = (y * pitch) + (COLOR_DEPTH/8 * x);

/*	//Access and assign each byte
    *(fb + offs    ) = (attr >> 0 ) & 0xFF; //BLUE
    *(fb + offs + 1) = (attr >> 8 ) & 0xFF; //GREEN
    *(fb + offs + 2) = (attr >> 16) & 0xFF; //RED
    *(fb + offs + 3) = (attr >> 24) & 0xFF; //ALPHA
*/

	//Access 32-bit together
	*((unsigned int*)(fb + offs)) = attr;
}


void clearscreen()
{
	for (int y = 0; y < SCREEN_HEIGHT; y++ )
		for (int x = 0; x < SCREEN_WIDTH; x++) {
				drawPixelARGB32(x, y, -1);
		}
}



void drawRect(int x1, int y1, int x2, int y2, unsigned int attr, int fill)
{
	for (int y = y1; y <= y2; y++ )
		for (int x = x1; x <= x2; x++) {
			if ((x == x1 || x == x2) || (y == y1 || y == y2))
				drawPixelARGB32(x, y, attr);
			else if (fill)
				drawPixelARGB32(x, y, attr);
		}
}



void drawImage(int x1, int y1, const unsigned int img[], int width, int height)
{
	int i = 0;
	for (int y = y1; y < y1 + height; y++ )
		for (int x = x1; x < x1 + width; x++) {
			drawPixelARGB32(x, y, img[i++]);
		}
}


void drawLine(int x1, int y1, int x2, int y2, unsigned int attr)
{
    int dx, dy, p, x, y;

    dx = x2-x1;
    dy = y2-y1;
    x = x1;
    y = y1;
    p = 2*dy-dx;

    while (x<x2) {
       if (p >= 0) {
    	   drawPixelARGB32(x,y,attr);
          y++;
          p = p+2*dy-2*dx;
       } else {
    	   drawPixelARGB32(x,y,attr);
          p = p+2*dy;
       }
       x++;
    }
}

void drawCircle(int x0, int y0, int radius, unsigned int attr, int fill)
{
    int x = radius;
    int y = 0;
    int err = 0;

    while (x >= y) {
		if (fill) {
		   drawLine(x0 - y, y0 + x, x0 + y, y0 + x, attr);
		   drawLine(x0 - x, y0 + y, x0 + x, y0 + y, attr);
		   drawLine(x0 - x, y0 - y, x0 + x, y0 - y, attr);
		   drawLine(x0 - y, y0 - x, x0 + y, y0 - x, attr);
		}

		drawPixelARGB32(x0 - y, y0 + x, attr);
		drawPixelARGB32(x0 + y, y0 + x, attr);
		drawPixelARGB32(x0 - x, y0 + y, attr);
		drawPixelARGB32(x0 + x, y0 + y, attr);
		drawPixelARGB32(x0 - x, y0 - y, attr);
		drawPixelARGB32(x0 + x, y0 - y, attr);
		drawPixelARGB32(x0 - y, y0 - x, attr);
		drawPixelARGB32(x0 + y, y0 - x, attr);

		if (err <= 0) {
			y += 1;
			err += 2*y + 1;
		}

		if (err > 0) {
			x -= 1;
			err -= 2*x + 1;
		}
    }
}


void drawChar(unsigned char ch, int x, int y, unsigned int attr, int zoom)
{
    unsigned char *glyph = (unsigned char *)&font + (ch < FONT_NUMGLYPHS ? ch : 0) * FONT_BPG;

    for (int i=1; i <= (FONT_HEIGHT*zoom); i++) {
		for (int j=0; j< (FONT_WIDTH*zoom); j++) {
			unsigned char mask = 1 << (j/zoom);
			unsigned int color = (*glyph & mask) ? attr: bgcolor; //TO-DO: test

			drawPixelARGB32(x+j, y+i, color);
		}
		glyph += (i % zoom) ? 0 : FONT_BPL;
    }
}




void drawString(int x, int y, char *s, unsigned int attr, int zoom)
{
    while (*s) {
       if (*s == '\r') {
          x = 0;
       } else if(*s == '\n') {
          x = 0; y += (FONT_HEIGHT*zoom);
       } else {
			drawChar(*s, x, y, attr, zoom);
			x += (FONT_WIDTH*zoom);
       }
       s++;
    }
}

void moveRect(int oldx, int oldy, int width, int height, int shiftx, int shifty)
{
    unsigned int newx = oldx + shiftx, newy = oldy + shifty;
    unsigned int xcount = 0, ycount = 0;
    unsigned int bitmap[width][height]; // This is very unsafe if it's too big for the stack...
    unsigned int offs;

    // Save the bitmap
    while (xcount < width) {
       while (ycount < height) {
          offs = ((oldy + ycount) * pitch) + ((oldx + xcount) * 4);

	  bitmap[xcount][ycount] = *((unsigned int*)(fb + offs));
	  ycount++;
       }
       ycount=0;
       xcount++;
    }
    // Wipe it out with background colour
    drawRect(oldx, oldy, oldx + width, oldy + width, -1, 1);

    // Draw it again
    for (int i=newx; i<newx + width; i++) {
        for (int j=newy; j<newy + height; j++) {
            offs = (j * pitch) + (i * 4);
	    *((unsigned int*)(fb + offs)) = bitmap[i-newx][j-newy];
        }
    }
}





void wait_msec(unsigned int n)
{
    register unsigned long f, t, r, expiredTime;

    // Get the current counter frequency (Hz)
    asm volatile ("mrs %0, cntfrq_el0" : "=r"(f));
    
    // Read the current counter value
    asm volatile ("mrs %0, cntpct_el0" : "=r"(t));
    
    // Calculate expire value for counter
    expiredTime = t + ( (f/1000)*n )/1000;
    do {
    	asm volatile ("mrs %0, cntpct_el0" : "=r"(r));
    } while(r < expiredTime);
}



void set_wait_timer(int set, unsigned int msVal) {
    static unsigned long expiredTime = 0; //declare static to keep value
    register unsigned long r, f, t;
    
    if (set) { /* SET TIMER */
        // Get the current counter frequency (Hz)
        asm volatile ("mrs %0, cntfrq_el0" : "=r"(f));

        // Read the current counter
        asm volatile ("mrs %0, cntpct_el0" : "=r"(t));

        // Calculate expired time:
        expiredTime = t + ( (f/1000)*msVal )/1000;
    } 
    else { /* WAIT FOR TIMER TO EXPIRE */
        do {
            asm volatile ("mrs %0, cntpct_el0" : "=r"(r));
        } while(r < expiredTime);
    }
}
