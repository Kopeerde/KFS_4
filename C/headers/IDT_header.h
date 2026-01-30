#pragma once
#include "./header.h"

typedef struct {
    uint16_t isr_low;
    uint16_t kernel_cs;
    uint8_t reserved;
    uint8_t attributes;
    uint16_t isr_high;
} __attribute__((packed)) idt_entry_t;

typedef struct {
    uint16_t limit;
    uint32_t base;
} __attribute__((packed)) idtr_t;

void exception_handler();

extern void* isr_stub_table[];
extern void clear_all_regs(void);
extern void kernel_panic(const char* msg);

void idt_init();