#include "../headers/header.h"
#include "../headers/IDT_header.h"

static	idtr_t idtr;
__attribute__((aligned(16))) static idt_entry_t idt[IDT_MAX_DESCRIPTORS];
static bool vectors[IDT_MAX_DESCRIPTORS];

void	exception_handler(int vector)
{
	switch (vector){
		case 0:
			ft_printk("\ndivision par zero impossible idiot !\n");
			break;
		case 1:
			ft_printk("\nErreur Debugger\n");
			break;
		case 2:
			ft_printk("\nErreur NMI\n");
			break;
		case 3:
			ft_printk("\nErreur Breakpoint reached\n");
			break;
		case 4:
			ft_printk("\nErreur Overflow\n");
			break;
		case 5:
			ft_printk("\nErreur bounds\n");
			break;
		case 6:
			ft_printk("\nErreur OPCode Invalide \n");
			break;
		case 7:
			ft_printk("\nErreur co-processor non disponible\n");
			break;
		case 8:
			ft_printk("\nErreur double fault\n");
			break;
		case 9:
			ft_printk("\nErreur Ecrasement segment co-processeur\n");
			break;
		case 10:
			ft_printk("\nErreur Segment de tache invalide\n");
			break;
		case 11:
			ft_printk("\nErreur segment absent\n");
			break;
		case 12:
			ft_printk("\nErreur stack fault\n");
			break;
		case 13:
			ft_printk("\nALERTE GENERAL !!!!!\n");
			break;
		case 14:
			ft_printk("\nTa réussis a avoir cette erreur ?!??\n");
			break;
		case 15:
			ft_printk("\nPas a toi ( c'est réservé, dégage ! )\n");
			break;
		case 16:
			ft_printk("\nRetourne apprendre les maths\n");
			break;
		case 17:
			ft_printk("\nErreur vérification de l'alignement \n");
			break;
		case 18:
			ft_printk("\nLa DDR1 te suffit plus ?\n");
			break;
		case 19:
			ft_printk("\nErreur SIMD virgule flotante\n");
			break;
		case 33:
			ft_printk("\nctrl + C détecter !\n");
			break;
		default :
			ft_printk("En vrai, j'en sait rien, GG à toi ! code erreur : %d !\n");
	}
	kernel_panic("Exception tri ggered");
	__asm__ volatile ("cli; hlt");
}

void    idt_set_descriptor(uint8_t vector, void* isr, uint8_t flags) {
	idt[vector].isr_low = (uint32_t)isr & 0xFFFF;
	idt[vector].kernel_cs = 0x08;
	idt[vector].reserved = 0;
	idt[vector].attributes = flags;
	idt[vector].isr_high = (uint32_t)isr >> 16;
}

void    idt_init() {
	idtr.base = (uint32_t)&idt[0];
	idtr.limit = sizeof(idt_entry_t) * IDT_MAX_DESCRIPTORS - 1;
	ft_memset(idt, 0, sizeof(idt));

	for (uint8_t v = 0; v < 48; v++) {
		idt_set_descriptor(v, isr_stub_table[v], 0x8E);
		vectors[v] = true;
	}
	asm volatile("lidt %0" : : "m"(idtr));
}
