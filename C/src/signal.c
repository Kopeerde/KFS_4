#include "../headers/signal.h"
#include "../headers/panic.h"
#include "../headers/header.h"


static signal_handler_t	signal_handlers[SIG_MAX] = {0};

void	signal_register(signal_t sig, signal_handler_t handler) {
	if (sig < SIG_MAX) {
		signal_handlers[sig] = handler;
	}
}

void	signal_raise(signal_t sig) {
	if (sig < SIG_MAX && signal_handlers[sig]) {
		signal_handlers[sig]();
	} else {
		kernel_panic("Unhandled signal");
	}
}

void	signal_schedule(signal_t sig) {
	ft_printk("Signal %d scheduled\n", sig);
	signal_raise(sig);
}

void	sigint_handler(void) {
	ft_printk("\n[SIGINT] Ctrl+C detected! Cleaning...\n");
	clear_all_regs();
	kernel_panic("SIGINT handled");
}