#include "../headers/header.h"
#include "../headers/GDT_header.h"
#include "../headers/IDT_header.h"

extern uint8_t		inb(uint16_t port);
extern void			outb(uint16_t port, uint8_t value);
extern size_t		terminal_row[NUM_PROFILES];
extern size_t		terminal_column[NUM_PROFILES];
extern uint8_t		terminal_color;
extern uint8_t		activ_user;

char kbd_buffer[256];

void irq1_handler() {
    uint8_t sc = inb(0x60);
    term_put_char('0' + (sc & 0xF));  // Debug
    outb(0x20, 0x20);  // EOI obligatoire !
}


void	pic_remap(){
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

int kbd_head = 0, kbd_tail = 0;

void keyboard_irq_handler() {
    char c = keyboard_getchar();  // Ton code existant !
    if (c != 0) {                 // Valide
        kbd_buffer[kbd_head] = c;
        kbd_head = (kbd_head + 1) % 256;
    }
    outb(0x20, 0x20);             // EOI
}


void kernel_main(void)
{
	GDT_init();
	pic_remap();
	term_init();
	idt_init();
	term_move_cursor();
	print_open_message();
	print_user();
	//init_all_profil();
	while (42) {
		ft_printk("%d - %d\n", kbd_tail, kbd_head);
		if (kbd_tail != kbd_head) {
			char c = kbd_buffer[kbd_tail];
			kbd_tail = (kbd_tail + 1) % 256;
			
			if (c == '\b') {
				if (terminal_column[activ_user] > 6) {
					terminal_column[activ_user]--;
					term_put_entry_at('\0', 7, terminal_column[activ_user], terminal_row[activ_user]);
					term_move_cursor();
				}
			}
			else if (c >= F1 && c <= F4)
				switch_profile(c - F1);
			else if (c == '\n') {
				check_cmd();
				print_user();
			}
			else if (c) {
				term_put_char(c);
			}
		}
    // Autres tâches ici (timer, etc.)
}
}