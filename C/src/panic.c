#include "../headers/panic.h"
#include "../headers/header.h"

void	kernel_panic(const char* msg) {
	asm("cli");
	ft_printk("KFS KERNEL PANIC: %s\n", msg);
	ft_printk("PANIC - Cleaning registers...\n");
	
	clear_all_regs();
	while(1) asm("hlt");
}
