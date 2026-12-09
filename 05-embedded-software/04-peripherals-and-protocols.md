---
title: "Peripherals and protocols"
tier: brief
crash: none
roles: [all]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Peripherals and protocols

> **Prereqs:** [MMIO and ISRs](02-mmio-and-isrs.md) · **Home of:** common peripherals and protocols · **Used by:** [embedded debugging](../09-debugging-profiling/06-embedded-debugging.md)

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- Common peripherals: **timers** (PWM, capture, periodic interrupts), GPIO, ADC, watchdog.
- **UART**: asynchronous, two wires, baud rate agreed in advance. **SPI**: synchronous, full duplex, clock + MOSI/MISO + chip select, fast. **I2C**: two wires (SDA/SCL), addressed, multi-device, slower.
- **CAN**: robust multi-master bus for automotive and industrial use with priority arbitration.
- Wireless and IoT: **BLE** for low-power short range; **MQTT** for publish/subscribe messaging over TCP.
- Low power: sleep modes, clock gating and waking on interrupts; choose the deepest sleep the latency allows.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *SPI vs I2C?* — SPI is faster and full duplex but needs a chip-select line per device; I2C uses two wires with addresses for many devices but is slower and half duplex.
2. *What does a watchdog do?* — Resets the system if software stops refreshing it, recovering from hangs.
3. *How does CAN resolve collisions?* — Bitwise arbitration on the identifier: the lowest ID (highest priority) wins without corrupting the frame.

</details>
<!-- p0:end -->

---

<!-- brief page: keep the 2-minute box plus short, complete basics. Drop sections that don't apply. -->

## Why it exists
Embedded systems talk to sensors, actuators, other chips and the cloud. A handful of peripherals and buses cover most of it, and interviews for embedded roles ask you to compare them and pick one.

## Mental model
| Bus | Wires | Clocking | Topology | Typical speed |
|---|---|---|---|---|
| UART | TX, RX | async (agreed baud) | point to point | 9.6 kbaud – few Mbaud |
| SPI | SCLK, MOSI, MISO, CS per device | sync, master clock | one master, many slaves | 1–50+ MHz |
| I2C | SDA, SCL (open drain) | sync, master clock | multi-master, 7/10-bit addresses | 100 k / 400 k / 1 MHz / 3.4 MHz |
| CAN / CAN FD | CANH, CANL (differential) | async with bit timing | multi-master bus, priority arbitration | 1 Mb/s / up to ~8 Mb/s data |

## Core concepts
- **Timers**: periodic interrupts (RTOS tick), **PWM** (motor/LED control: duty cycle = on-time/period), input capture (measure pulse width/frequency), output compare.
- **GPIO**: input/output, pull-ups/downs, open-drain, alternate functions, edge interrupts (debounce mechanical inputs).
- **ADC/DAC**: resolution (12-bit), sampling rate, reference voltage; DMA for continuous sampling; Nyquist and anti-aliasing filters.
- **Watchdog**: resets the system if not refreshed in time; refresh only when the system is truly healthy (not from a timer ISR).
- **UART**: start bit, 8 data bits, optional parity, stop bit(s) (8N1); both sides must agree on baud; RS-232/RS-485 are physical layers.
- **SPI**: four modes (CPOL/CPHA); full duplex shift register exchange; fast, simple, no addressing or acknowledgement.
- **I2C**: start/stop conditions, address + R/W bit, ACK/NACK per byte, clock stretching; pull-up resistors set rise time and max speed.
- **CAN**: message IDs (11/29-bit) double as priority; bitwise arbitration without collisions; CRC and error counters; CAN FD raises payload to 64 bytes and the data-phase bit rate.
- **BLE**: GAP (advertising, connections) and GATT (services, characteristics); low duty-cycle radio for battery devices.
- **MQTT**: publish/subscribe over TCP via a broker; topics, QoS 0/1/2, retained messages, last will.
- **Low power**: sleep/stop/standby modes, clock gating, wake on interrupt/RTC; current budgets in µA.

## In my work
Earlier embedded work (STM32/ESP32, FreeRTOS, BLE, MQTT) covered this layer. It's less central to NPU compiler work, but useful for edge-AI roles where sensors feed models on MCUs or NPUs (microphone over I2S → keyword spotting, camera over MIPI → vision model).

## Across the industry
| Domain | Typical interfaces |
|---|---|
| Automotive | CAN/CAN FD, LIN, automotive Ethernet |
| Industrial | RS-485/Modbus, CAN, EtherCAT |
| Consumer IoT | BLE, Wi-Fi, MQTT, I2C sensors |
| Cameras/displays | MIPI CSI-2/DSI |

## Gotchas
- I2C bus hangs when a slave holds SDA low after a reset mid-transfer; clock out 9 pulses to recover.
- Wrong SPI mode gives shifted or garbage bits.
- UART baud error above ~2–3% between ends corrupts frames.

## Recall
- Q:: UART wires? ;; A:: TX and RX (plus ground).
- Q:: What is PWM? ;; A:: Pulse-width modulation: a digital signal whose duty cycle encodes a value.
- Q:: What is MQTT? ;; A:: A lightweight publish/subscribe messaging protocol over TCP.
- Q:: Why use BLE? ;; A:: Low-power short-range wireless communication.
- Q:: I2C lines? ;; A:: SDA (data) and SCL (clock).

## You can now…
- [ ] Compare UART, SPI, I2C and CAN and choose one for a design
- [ ] Configure a timer for PWM and a watchdog correctly
- [ ] Explain BLE GATT and MQTT publish/subscribe

## References
- NXP I2C-bus specification (UM10204)
- Bosch CAN specification and CAN FD documents
- Bluetooth Core Specification (GATT overview)
- MQTT v5.0 specification (OASIS)
