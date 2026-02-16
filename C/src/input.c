#include "../headers/header.h"

extern uint8_t inb(uint16_t port);

static const char	scancode_QWERTYset1[128] = {
	0, '`', '1', '2', '3', '4', '5', '6', '7', '8', '9', '0', '-', '=', '\b', //0 -> 14
	'\t', 'q', 'w', 'e', 'r', 't', 'y', 'u', 'i', 'o', 'p', '[', ']', '\n', // !5 -> 28
	0, 'a', 's', 'd', 'f', 'g', 'h', 'j', 'k', 'l', ';', '\'', '`', 0, '\\', // 29 -> 43
	'z', 'x', 'c', 'v', 'b', 'n', 'm', ',', '.', '/', 0, // 44 -> 54
	0, 0, ' ', 0, F1, F2, F3, F4}; // 55 -> 59

static const char	scancode_QWERTYset2[128] = {
	0, '~', '!', '@', '#', '$', '%', '^', '&', '*', '(', ')', '_', '+', '\b',
	'\t', 'Q', 'W', 'E', 'R', 'T', 'Y', 'U', 'I', 'O', 'P', '{', '}', '\n',
	0, 'A', 'S', 'D', 'F', 'G', 'H', 'J', 'K', 'L', ':', '\"', '`', 0, '\\',
	'Z', 'X', 'C', 'V', 'B', 'N', 'M', '<', '>', '?', 0, 
	0, 0, ' ', 0, F1, F2, F3, F4};

static const char scancode_AZERTYset1[128] = {
	0,  '&', '1', '2', '3', '4', '5', '6', '7', '8', '9', '0', ')', '=', '\b', // 0 -> 14
	'\t', 'a', 'z', 'e', 'r', 't', 'y', 'u', 'i', 'o', 'p', '^', '$', '\n',    // 15 -> 28
	0,  'q', 's', 'd', 'f', 'g', 'h', 'j', 'k', 'l', 'm', ' ', '*', 0, '\\',   // 29 -> 43
	'w', 'x', 'c', 'v', 'b', 'n', ',', ';', ':', '!', 0,                       // 44 -> 54
	0, 0, ' ', 0, F1, F2, F3, F4                                              // 55 -> 59
};

static const char scancode_AZERTYset2[128] = {
	0,  '1', '&', ' ', '"', '\'', '(', '-', ' ', '_', ' ', ' ', ')', '+', '\b',
	'\t', 'A', 'Z', 'E', 'R', 'T', 'Y', 'U', 'I', 'O', 'P', '^', '$', '\n',
	0,  'Q', 'S', 'D', 'F', 'G', 'H', 'J', 'K', 'L', 'M', '%', ' ', 0, '\\',
	'W', 'X', 'C', 'V', 'B', 'N', '?', '.', '/', ' ', 0,
	0, 0, ' ', 0, F1, F2, F3, F4
};

char keyboard_getchar(void)
{
	static bool shift_pressed = false;
	static bool	alt_pressed = false;
	static bool	langue = false;
	uint8_t scancode = inb(0x60);

	switch (scancode)
	{
		case 42:
			shift_pressed = true;
			if (alt_pressed)
				langue = !langue;
			return 0;
		case 56:
			alt_pressed = true;
			if (shift_pressed)
				langue = !langue;
			return 0;
		case 170:
			shift_pressed = false;
			return 0;

		case 184:
			alt_pressed = false;
			return 0;

		default:
			if (scancode & 0x80)
				return 0;
			if (!langue)
			{
				if (!shift_pressed)
					return scancode_QWERTYset1[scancode];
				else
					return scancode_QWERTYset2[scancode];
			}
			else
			{
				if (!shift_pressed)
					return scancode_AZERTYset1[scancode];
				else
					return scancode_AZERTYset2[scancode];
			}
	}
	return 0;
}
