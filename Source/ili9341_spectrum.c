#include "ili9341_spectrum.h"

void ILI9341_DrawLine(uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2, uint16_t color, uint16_t line_thick) {
		/* Code by Tilen Majerle: https://github.com/MaJerle */
		
		int16_t dx, dy, sx, sy, err, e2; 	
		uint16_t temp;	// short temp;
	
		if (x2 > ILI9341_WIDTH || x2 > ILI9341_WIDTH || y2 > ILI9341_HEIGHT || y2 > ILI9341_HEIGHT)
				return;
	
		dx = abs(x2 - x1);
		dy = abs(y2 - y1);

		// okomita crta
		if (dx == 0) {
				if (y1 > y2) {
						temp = y2;
						y2 = y1;
						y1 = temp;
				}
				do {
						for (uint8_t i = 0; i < line_thick; i++) {
								ILI9341_DrawPixel(x1 + i, y1, color);
						}
						y1++;
				} while (y2 >= y1);
				return;
		}
	
		// vodoravna crta
		if (dy == 0) {
				if (x1 > x2) {
						temp = x2;
						x2 = x1;
						x1 = temp;
				}
				do {
						for (uint8_t i = 0; i < line_thick; i++) {
								ILI9341_DrawPixel(x1, y1 + i, color);
						}
						x1++;
				} while (x2 >= x1);
				return;
		}
	
		sx = (x1 < x2) ? 1 : -1; 
		sy = (y1 < y2) ? 1 : -1; 
		err = ((dx > dy) ? dx : -dy) / 2; 

		while (1) {
				ILI9341_DrawPixel(x1, y1, color); 
				if (x1 == x2 && y1 == y2) {
						break;
				}
				e2 = err; 
				if (e2 > -dx) {
						err -= dy;
						x1 += sx;
				} 
				if (e2 < dy) {
						err += dx;
						y1 += sy;
				} 
		}
}

void ILI9341_DrawRectangle(uint16_t x, uint16_t y, uint16_t width, uint16_t height, uint16_t line_color, uint16_t line_thick, uint16_t fill_color) {
		
		ILI9341_FillRectangle(x, y, width, height, fill_color);
	
		ILI9341_DrawLine(x, y, x + width - 1, y, line_color, line_thick);
		ILI9341_DrawLine(x, y, x, y + height - 1, line_color, line_thick);
		ILI9341_DrawLine(x, y + height - line_thick, x + width - 1, y + height - line_thick, line_color, line_thick);
		ILI9341_DrawLine(x + width - line_thick, y, x + width - line_thick, y + height - 1, line_color, line_thick);
}

void ILI9341_DrawCircle(int16_t x1, int16_t y1, int16_t radius, uint16_t line_color, uint16_t fill_color) {
		/* Code by Tilen Majerle: https://github.com/MaJerle */
	
		int16_t f = 1 - radius;
		int16_t ddF_x = 1;
		int16_t ddF_y = -2 * radius;
		int16_t x = 0;
		int16_t y = radius;

    ILI9341_DrawPixel(x1, y1 + radius, line_color);
    ILI9341_DrawPixel(x1, y1 - radius, line_color);
    ILI9341_DrawPixel(x1 + radius, y1, line_color);
    ILI9341_DrawPixel(x1 - radius, y1, line_color);

    while (x < y) {
        if (f >= 0) {
            y--;
            ddF_y += 2;
            f += ddF_y;
        }
        x++;
        ddF_x += 2;
        f += ddF_x;

        ILI9341_DrawPixel(x1 + x, y1 + y, line_color);
        ILI9341_DrawPixel(x1 - x, y1 + y, line_color);
        ILI9341_DrawPixel(x1 + x, y1 - y, line_color);
        ILI9341_DrawPixel(x1 - x, y1 - y, line_color);

        ILI9341_DrawPixel(x1 + y, y1 + x, line_color);
        ILI9341_DrawPixel(x1 - y, y1 + x, line_color);
        ILI9341_DrawPixel(x1 + y, y1 - x, line_color);
        ILI9341_DrawPixel(x1 - y, y1 - x, line_color);
				
				if (fill_color != line_color) {
						ILI9341_DrawLine(x1 - x + 1, y1 + y, x1 + x - 1, y1 + y, fill_color, 1);
						ILI9341_DrawLine(x1 - x + 1, y1 - y, x1 + x - 1, y1 - y, fill_color, 1);
						ILI9341_DrawLine(x1 - y + 1, y1 + x, x1 + y - 1, y1 + x, fill_color, 1);
						ILI9341_DrawLine(x1 - y + 1, y1 - x, x1 + y - 1, y1 - x, fill_color, 1);
				}
    }
		if (fill_color != line_color) {
				ILI9341_DrawLine(x1 - radius + 1, y1, x1 + radius - 1, y1, fill_color, 1);
		}
}


uint16_t grid_xstart, grid_ystart, axis_thick, hor_lines, ver_lines;

void ILI9341_DrawGrid(uint16_t x, uint16_t y, uint16_t line_color, uint16_t fill_color, uint16_t vertical_lines, uint16_t horizontal_lines) {
		grid_xstart = x;
		grid_ystart = y;
		hor_lines = horizontal_lines;
		ver_lines = vertical_lines;
		ILI9341_DrawRectangle(x, y, ILI9341_WIDTH - 2*x, ILI9341_HEIGHT - 2*y, line_color, 1, fill_color);
		// vertikalne linije
		uint16_t step = (ILI9341_WIDTH - 2 * grid_xstart) / vertical_lines;
		for (uint16_t i = 0; i < (ILI9341_WIDTH - grid_xstart - 1); i = i + step) {
				if (i == 0)
						continue;
				ILI9341_DrawLine(x + i - 1, y, x + i - 1, ILI9341_HEIGHT - y, line_color, 1);		// mozda x+i-1
				ILI9341_DrawLine(x + i - 1, ILI9341_HEIGHT - y, x + i - 1, ILI9341_HEIGHT - y + 5, ILI9341_BLACK, 2);
		}

		// simetricne horizontalne linije
		// pozitivni dio
		uint16_t y_zero = ILI9341_HEIGHT / 2;
		step = (uint16_t)(y_zero	- grid_ystart) / (horizontal_lines / 2);
		for (uint16_t j = 0; j < y_zero - grid_ystart + 1; j = j + step) {
				ILI9341_DrawLine(grid_xstart, y_zero - j, ILI9341_WIDTH - grid_xstart, y_zero - j, line_color, 1);
				ILI9341_DrawLine(grid_xstart - 5, y_zero - j, grid_xstart, y_zero - j, ILI9341_BLACK, 2);
		}
		// negativni dio
		for (uint16_t j = 0; j < y_zero - grid_ystart + 1; j = j + step) {
				ILI9341_DrawLine(grid_xstart, y_zero + j, ILI9341_WIDTH - grid_xstart, y_zero + j, line_color, 1);
				ILI9341_DrawLine(grid_xstart - 5, y_zero + j, grid_xstart, y_zero + j, ILI9341_BLACK, 2);
		}
		
		// podebljane koordinatne osi
		axis_thick = 2;
		ILI9341_DrawLine(x, ILI9341_HEIGHT / 2, ILI9341_WIDTH - x, ILI9341_HEIGHT / 2, ILI9341_BLACK, 2);	// x os
		ILI9341_DrawLine(x, y, x, ILI9341_HEIGHT - y, ILI9341_BLACK, 2);	// y os
}

void ILI9341_NameGraph(const char* title, uint16_t color, uint16_t bgcolor) {
		FontDef font = Font_7x10;	// font je fiksan
		uint16_t y = 5;
		ILI9341_TextAllignCenter(title, y, color, bgcolor, font);
}

void ILI9341_NameXAxis(const char* x_label, uint16_t color, uint16_t bgcolor) {
	  FontDef font =  Font_7x10;	// font je fiksan, 7 siroko, 10 visoko
		uint16_t y = ILI9341_HEIGHT - 10;	
		ILI9341_TextAllignCenter(x_label, y, color, bgcolor, font);
}

void ILI9341_NameYAxis(const char* y_label, uint16_t color, uint16_t bgcolor) {
		FontDef font = Font_7x10;
		ILI9341_WriteVerticalString(y_label, font, color, bgcolor);
}

void ILI9341_TextAllignCenter(const char* label, uint16_t y, uint16_t color, uint16_t bgcolor, FontDef font) {
		uint32_t len = strlen(label) / 2;
		uint16_t x = (ILI9341_WIDTH / 2) - font.width * len;
		ILI9341_WriteString(x, y, label, font, color, bgcolor);
}

void ILI9341_SetInterval(uint16_t end_value) {		// dodjeljuje brojcane vrijednosti y-linijama
		FontDef font = Font_7x10;
		uint16_t char_color = ILI9341_BLACK;
		uint16_t bgcolor = 	ILI9341_GREEN;
		uint16_t x = grid_xstart - 7 - font.width * 2;
		uint16_t numb_step = end_value / (hor_lines / 2);
		char buffer[10];
		snprintf(buffer, sizeof(buffer), "%d", 0);
		const char *text = buffer;
	
		// svakoj horizontalnoj liniji dodijeli vrijednost
		// pozitivne 
		uint16_t y_zero = ILI9341_HEIGHT / 2;
		uint16_t step = (uint16_t)(y_zero	- grid_ystart) / (hor_lines / 2);
		for (uint16_t j = 0; j < hor_lines / 2 + 1; j++) {
				snprintf(buffer, sizeof(buffer), "%d", numb_step * j);
				ILI9341_WriteString(x, y_zero - j * step, text, font, char_color, bgcolor);
		}
		for (uint16_t i = 1; i < hor_lines / 2 + 1; i++) {
				snprintf(buffer, sizeof(buffer), "%d", - numb_step * i);
				ILI9341_WriteString(x, y_zero + i * step, text, font, char_color, bgcolor);
		}
}

double waveform[1000];
uint16_t active[ILI9341_WIDTH];		// cuva y na kojem je obojani piksel

volatile uint32_t wave_offset = 0;

void generateSineWave(void) {
    for (int i = 0; i < 1000; i++) {
        float angle = 2.0f * PI * 4 * i / 1000;
        waveform[i] = sinf(angle);
    }
}

void generateTriangleWave() {
    for (int i = 0; i < 1000; i++) {
        float phase = ((float)i / 1000) * 4;

        if (phase < 0.25f) {
            waveform[i] = 4.0f * phase; // 0 ? 1
        } else if (phase < 0.75f) {
            waveform[i] = 2.0f - 4.0f * phase; // 1 ? -1
        } else {
            waveform[i] = -4.0f + 4.0f * phase; // -1 ? 0
        }
    }
}

uint16_t getGridColor(uint16_t x, uint16_t y) {
		x = x - grid_xstart + 1;
		y = y - grid_ystart + 1;
		if (y + grid_ystart - 1 == ILI9341_HEIGHT / 2 || y + grid_ystart - 1 == ILI9341_HEIGHT / 2 + 1) {
				return ILI9341_BLACK;
		}
    else if (x % ((ILI9341_WIDTH - 2 * grid_xstart) / ver_lines) == 0 || (y - 1) % ((ILI9341_HEIGHT - 2 * grid_ystart) / hor_lines) == 0) { 
				return ILI9341_COLOR565(190, 190, 190);
    }
		return ILI9341_WHITE;
}

void drawInitialWaveWindow(void) {
    uint16_t origin_y = ILI9341_HEIGHT / 2;
    double amplitude = 50.0;

    for (uint16_t x = grid_xstart + axis_thick + 1; x < ILI9341_WIDTH - grid_xstart; x++) {
        uint16_t y = origin_y - (int)(amplitude * waveform[x + wave_offset]);
        active[x] = y;
        ILI9341_DrawPixel(x, y, ILI9341_GREEN);
    }
}

void shiftWaveWindow(int8_t direction) {
	  // pomak kolko smo se pomaknuli lijevo ili desno je zapamceno u wave_offsetu
    uint16_t origin_y = ILI9341_HEIGHT / 2;
    double amplitude = 50.0;
		uint16_t new_color = ILI9341_WHITE;
	
		if (direction == 1) {
				for (uint16_t index = grid_xstart + axis_thick; index < ILI9341_WIDTH - grid_xstart - 1; index++) {
						// prvi lijevi se gubi, odnosno preko njega se prepisuje jer nije bitan
						// prvi desni je novi iz waveforma
					  if (index == ILI9341_WIDTH - grid_xstart - 2) {
								new_color = getGridColor(index, active[index]);
								ILI9341_DrawPixel(index, active[index], new_color);
						    active[index] = origin_y - (int)(amplitude * waveform[ILI9341_WIDTH - grid_xstart + wave_offset - 1]);		// novi podatak iz waveforma
						}		
						else {
								if (active[index] == active[index + 1]) {		// ako piksel ostaje isto obojan
										active[index] = active[index + 1];
								} else {
										new_color = getGridColor(index, active[index]);
										ILI9341_DrawPixel(index, active[index], new_color);
										active[index] = active[index + 1];
								}
						}
						ILI9341_DrawPixel(index, active[index], ILI9341_GREEN);
				}	
		}
		else {
				for (uint16_t index = ILI9341_WIDTH - grid_xstart - 1; index > grid_xstart + axis_thick; index--) {
						// prvi desni se gubi, odnosno preko njega se prepisuje jer nije bitan
						// prvi lijevi je novi iz waveforma
					  if (index == grid_xstart + axis_thick + 1) {
								new_color = getGridColor(index, active[index]);
								ILI9341_DrawPixel(index, active[index], new_color);
						    active[index] = origin_y - (int)(amplitude * waveform[grid_xstart + axis_thick + wave_offset]);		// novi podatak iz waveforma
						}		
						else {
								if (active[index] == active[index - 1]) {		// ako piksel ostaje isto obojan
										// new_color = ILI9341_BLUE;
										active[index] = active[index - 1];
								} else {
										new_color = getGridColor(index, active[index]);
										ILI9341_DrawPixel(index, active[index], new_color);
										active[index] = active[index - 1];
								}
						}
						ILI9341_DrawPixel(index, active[index], ILI9341_GREEN);
				}
		}
}

int jet_colormap_rgb565(float val, float minVal, float maxVal) {
		/* Code by Erik Nordeus https://blog.habrador.com */
	
    if (val < minVal) val = minVal;
    if (val > maxVal) val = maxVal - 0.0001f;

    float d = maxVal - minVal;
    if (d == 0.0f) {
        val = 0.5f;
    } else {
        val = (val - minVal) / d;
    }

    float m = 0.25f;
    int num = (int)(val / m);
    if (num > 3) num = 3;

    float s = (val - num * m) / m;

    float r = 0.0f, g = 0.0f, b = 0.0f;

    // blue -> cyan -> green -> yellow -> red
    switch (num) {
        case 0:
            r = 0.0f;
            g = s;
            b = 1.0f;
            break;
        case 1:
            r = 0.0f;
            g = 1.0f;
            b = 1.0f - s;
            break;
        case 2:
            r = s;
            g = 1.0f;
            b = 0.0f;
            break;
        case 3:
            r = 1.0f;
            g = 1.0f - s;
            b = 0.0f;
            break;
    }

    // Skaliranje na 0–255
    uint8_t R8 = (uint8_t)(r * 255.0f);
    uint8_t G8 = (uint8_t)(g * 255.0f);
    uint8_t B8 = (uint8_t)(b * 255.0f);

    return ILI9341_COLOR565(R8, G8, B8);
}

void shiftDSpecWindow() {
		uint16_t x = 95;
		uint16_t y = 100;
		uint16_t x_end = 225;
		uint16_t y_end = 150;
		uint16_t new_color;

		for (uint16_t i = y_end; i > y; i--) {
				for (uint16_t j = x; j <= x_end; j++) {
						new_color = ILI9341_ReadPixel(j, i - 1);
						
						if (new_color == ILI9341_WHITE) {		// kad se crta pocetno stanje
								new_color = jet_colormap_rgb565(waveform[j + wave_offset], -1.0f, 1.0f);
						}
						ILI9341_DrawPixel(j, i, new_color);
				}
		}
		
		// prvi redak uvijek ima nove vrijednosti
		for (uint16_t j = x; j <= x_end; j++) {
				new_color = jet_colormap_rgb565(waveform[j + wave_offset], -1.0f, 1.0f);
				ILI9341_DrawPixel(j, y, new_color);
		}
}

void encoderCallback(int8_t direction, uint8_t mode) {
    wave_offset = (wave_offset + direction + 1000) % 1000;
		if (mode == 1) shiftWaveWindow(direction);
}
