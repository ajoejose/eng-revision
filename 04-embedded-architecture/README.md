# Embedded architecture

Part A — The machine · home of: cache maintenance for DMA, heterogeneous SoCs

| # | Page | Tier | Crash path | Covers |
|---|---|---|---|---|
| 01 | [MCUs, application processors and SoCs](01-mcu-mpu-soc.md) | brief | none | classes of embedded processors, where NPUs sit in an SoC (note: MPU also means memory protection unit) |
| 02 | [The Arm Cortex family](02-arm-cortex-family.md) | brief | none | Cortex-M vs R vs A, privilege levels, exception levels, use cases |
| 03 | [Memory maps and on-chip buses](03-memory-map-and-buses.md) | brief | none | flash, SRAM, TCM, peripherals, XIP, AHB/APB/AXI, bus matrix, AXI IDs and ordering |
| 04 | [Interrupt controllers](04-interrupt-controllers.md) | brief | none | NVIC (vector table, priorities, tail-chaining) vs GIC (no per-IRQ vector table; SGI/PPI/SPI/LPI, ITS) |
| 05 | [Memory protection and TrustZone](05-memory-protection-and-trustzone.md) | brief | none | MPU vs MMU, TrustZone-M (SAU, secure gateways) vs TrustZone-A (EL3 monitor) |
| 06 | [Caches, DMA and coherence in SoCs](06-caches-dma-coherence.md) | brief | 4w | cache clean/invalidate for DMA, DMB/DSB/ISB barriers, memory attributes, ACE/ACP ports, SMMU |
| 07 | [DSP extensions and fixed-point](07-dsp-and-fixed-point.md) | brief | none | Cortex-M DSP extension, Helium/MVE (Armv8.1-M only), fixed-point arithmetic, saturation, CMSIS-DSP/CMSIS-NN |
| 08 | [Heterogeneous SoCs](08-heterogeneous-soc.md) | brief | 4w | Zynq, Zynq UltraScale+, Versal (PS + PL + AIE + NoC), phone SoCs (CPU + GPU + NPU + DSP) |
| 09 | [FPGA fabric and embedded RISC-V](09-fpga-and-riscv.md) | brief | none | LUTs, BRAM/URAM, DSP slices, routing; RISC-V embedded profiles and custom extensions |
