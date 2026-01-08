/***************************************************************************
;                Commodore 64 Sierpinski Fractal 
;
;           Copyright (C) 2026 By Ulrik Hørlyk Hjort
;
; Permission is hereby granted, free of charge, to any person obtaining
; a copy of this software and associated documentation files (the
; "Software"), to deal in the Software without restriction, including
; without limitation the rights to use, copy, modify, merge, publish,
; distribute, sublicense, and/or sell copies of the Software, and to
; permit persons to whom the Software is furnished to do so, subject to
; the following conditions:
;
; The above copyright notice and this permission notice shall be
; included in all copies or substantial portions of the Software.
;
; THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND,
; EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF
; MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND
; NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE
; LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION
; OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION
; WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.
; ***************************************************************************/
#include <stdint.h>
#include "colors.h"
#include <cbm.h>

#define VICII_CTRL_REG 53265L
#define VICIIMEM_CTRL_REG 53272L
#define SCREEN_MEM 1024L
#define BITMAP_MEM 8192L

static uint16_t seed = 0xACE1;  // arbitrary nonzero seed

// I turned the random and plot functions into macros since
// they didn't inline very well for some (unknown) reason.
// As macros there is a significant performance boost

#define rand6502(UPPER) \
    (seed = (seed >> 1) ^ (-(seed & 1u) & 0xB400u), (uint8_t)(seed % (UPPER)))


#define plot(X,Y)    { \
		uint8_t *bm = (uint8_t * ) (BITMAP_MEM+320*(Y>>3)+8*(X>>3)+(Y & 7)); \
  	    uint8_t by = *bm; \
	    *bm = by | (1 << (( 7-X & 7)));	 \
	   }


uint8_t *screen_top = (uint8_t *) SCREEN_MEM;
uint8_t *ctrl1_p = (uint8_t *) VICII_CTRL_REG;
uint8_t *mem_p = (uint8_t *) VICIIMEM_CTRL_REG;


void srand6502(uint8_t s) {seed = s;}


void init() {
	uint8_t *bm = (uint8_t * ) BITMAP_MEM;
	uint16_t u=0;

	*ctrl1_p = *ctrl1_p | 32; // Activate  high resolution graphic
	*mem_p = *mem_p | 8; // Set color map to 1024 and bitmap to 8192

	for (u=0; u < 8000; u++) *(bm+u) = 0; // Clear bitmap
	for (u=1024; u < 2024; u++) *((uint8_t *)u) = (WHITE<<4) | BLACK; // pixel_color *16 + cell_background	
}
	

void sierpinski() {
	uint16_t a1 = 160;
	uint16_t a2 = 0;

	uint16_t b1 = 0;
	uint16_t b2 = 199;

	uint16_t c1 = 319;
	uint16_t c2 = 199;

	uint16_t p1 = 150;
	uint16_t p2 = 63;			
	
	plot(a1,a2);
	plot(b1,b2);
	plot(c1,c2);

	while (1) {		
		switch (rand6502(3)) {			
		case 0 :
			p1 = (a1 + p1) >> 1;
			p2 = (a2 + p2) >> 1;			
			break;
		case 1 :
			p1 = (b1 + p1) >> 1;
			p2 = (b2 + p2) >> 1;			
			break;				
		case 2 :
			p1 = (c1 + p1)  >> 1;
			p2 = (c2 + p2) >> 1;			
			break;				
		}
		plot(p1,p2);		
		p1 = p1 + (1-rand6502(2)); // A little randomness to avoid to get stuck in a plot loop
	}
}



int main() {

	init();
	sierpinski();

	return 0;
}
