#include "../headers/header.h"
#include "../headers/IDT_header.h"

extern void outb(uint16_t port, uint8_t value);
void*		irq_handlers[16];

void	irq_handler(uint8_t irq) {
	if (irq_handlers[irq]) 
		((void(*)())irq_handlers[irq])();
	
	if (irq < 8) 
		outb(0x20, 0x20);
	else {
		outb(0x20, 0xA0);  // Slave
		outb(0x20, 0x20);  // Maître
	}
}
void irq_install(uint8_t irq, void (*handler)()) {
	irq_handlers[irq] = handler;
}