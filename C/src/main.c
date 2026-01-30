#include "../headers/header.h"
#include "../headers/GDT_header.h"
#include "../headers/IDT_header.h"
#include "../headers/signal.h"

extern uint8_t		inb(uint16_t port);
extern void			outb(uint16_t port, uint8_t value);
extern size_t		terminal_row[NUM_PROFILES];
extern size_t		terminal_column[NUM_PROFILES];
extern uint8_t		terminal_color;
extern uint8_t		activ_user;

void	pic_remap() {
	outb(0x11, 0x20);
	outb(0x11, 0xA0);
	outb(0x20, 0x20);
	outb(0x28, 0xA0);
	outb(0x04, 0x21);
	outb(0x02, 0xA1);
	outb(0x01, 0x21);
	outb(0x01, 0xA1);
	outb(0xFD, 0x21);
}

void	kernel_main(void)
{
	GDT_init();
	pic_remap();
	term_init();
	idt_init();
	term_move_cursor();
	print_open_message();
	print_user();
	init_all_profil();
	signal_register(SIGINT, sigint_handler);
	signal_register(SIGSEGV, (signal_handler_t)kernel_panic);
	while (42){
		uint8_t status = inb(0x64);
		if (status & 1)
		{
			char c = keyboard_getchar();
			if (c == '\b') {
				if (terminal_column[activ_user] > 6)
				{
					terminal_column[activ_user]--;
					term_put_entry_at('\0', 7, terminal_column[activ_user], terminal_row[activ_user]);
					term_move_cursor();
				}
			}
			else if (c >= F1 && c <= F4)
				switch_profile(c - F1);
			else if (c)
			{
				if (c == '\n'){
					check_cmd();
					print_user();
				}
				else {
					term_put_char(c);
				}
			}
		}
	}
}