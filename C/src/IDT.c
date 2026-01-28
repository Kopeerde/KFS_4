#include "../headers/header.h"
#include "../headers/IDT_header.h"

static idtr_t idtr;
__attribute__((aligned(16))) static idt_entry_t idt[IDT_MAX_DESCRIPTORS];
static bool vectors[IDT_MAX_DESCRIPTORS];

void exception_handler(int vector)
{
	switch (vector){
		case 0:
			ft_printk("\ndivision par zero impossible idiot !\n", vector);
			break;
		default : 	
			ft_printk("KFS4 Exception #%d !\n", vector);
	}
	__asm__ volatile ("cli; hlt"); // Completely hangs the computer
}

void idt_set_descriptor(uint8_t vector, void* isr, uint8_t flags) {
    idt[vector].isr_low = (uint32_t)isr & 0xFFFF;
    idt[vector].kernel_cs = 0x08;
    idt[vector].reserved = 0;
    idt[vector].attributes = flags;
    idt[vector].isr_high = (uint32_t)isr >> 16;
}

void idt_init() {
    idtr.base = (uint32_t)&idt[0];
    idtr.limit = sizeof(idt_entry_t) * IDT_MAX_DESCRIPTORS - 1;
    ft_memset(idt, 0, sizeof(idt));  // ZÉRO OBLIGATOIRE !

    // Exceptions 0-31 + IRQs 32-47
    for (uint8_t v = 0; v < 48; v++) {
        idt_set_descriptor(v, isr_stub_table[v], 0x8E);  // Interrupt Gate
        vectors[v] = true;
    }
    asm volatile("lidt %0" : : "m"(idtr));
}
