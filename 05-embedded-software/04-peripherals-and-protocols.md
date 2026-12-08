---
title: "Peripherals and protocols"
tier: brief
crash: none
roles: [all]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Peripherals and protocols

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** timers, GPIO, ADC, watchdog, UART, SPI, I2C, CAN, BLE/MQTT, low-power modes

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
TODO

## Mental model
TODO (one analogy + one diagram + where the analogy breaks)

## Core concepts
TODO

## In my work
TODO (public sources only. Prompts: why does XDNA do it this way? what breaks if…? why does NVIDIA differ?)

## Across the industry
TODO (one comparison table)

## Gotchas
TODO

## Recall
- Q:: UART wires? ;; A:: TX and RX (plus ground).
- Q:: What is PWM? ;; A:: Pulse-width modulation: a digital signal whose duty cycle encodes a value.
- Q:: What is MQTT? ;; A:: A lightweight publish/subscribe messaging protocol over TCP.
- Q:: Why use BLE? ;; A:: Low-power short-range wireless communication.
- Q:: I2C lines? ;; A:: SDA (data) and SCL (clock).

## You can now…
- [ ] TODO

## References
TODO
