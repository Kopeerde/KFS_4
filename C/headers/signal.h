#pragma once

typedef enum {
    SIGINT = 2,
    SIGTERM = 15,
    SIGSEGV = 11,
    SIG_MAX
} signal_t;

typedef void (*signal_handler_t)(void);  // Callback sans args

void    signal_register(signal_t sig, signal_handler_t handler);
void    signal_raise(signal_t sig);
void    signal_schedule(signal_t sig);
void    sigint_handler(void);
