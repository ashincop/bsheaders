#pragma once
#include <stdint.h>
void route_gsi(uint32_t gsi, uint8_t vector, uint8_t target_apic_id, uint8_t masked);
void detect_ioapic();
extern uint32_t irq_to_gsi[24];
extern uint64_t g_lapic_addr;