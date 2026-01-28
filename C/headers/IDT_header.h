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

// __attribute__((noreturn))
void exception_handler();

extern void* isr_stub_table[];
//static idtr_t idtr;
//__attribute__((aligned(16))) static idt_entry_t idt[IDT_MAX_DESCRIPTORS];
//static bool vectors[IDT_MAX_DESCRIPTORS];

void idt_init();