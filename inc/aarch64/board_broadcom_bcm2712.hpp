/*
 * Board-Specific Configuration: Broadcom BCM2712 (Raspberry Pi 5)
 *
 * Copyright (C) 2026 John LeClair
 *
 * This file is part of the NOVA microhypervisor.
 *
 * NOVA is free software: you can redistribute it and/or modify it
 * under the terms of the GNU General Public License version 2 as
 * published by the Free Software Foundation.
 *
 * NOVA is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License version 2 for more details.
 */

#pragma once

#define RAM_BASE    0x0         // 0x0 - ..., TF-A at 0x0 - 0x7ffff

#ifndef __ASSEMBLER__

#include "board_defaults.hpp"

// Values from the Raspberry Pi device tree (bcm2712.dtsi): 4x Cortex-A76 started
// with PSCI (SMC), GIC-400, and the debug UART (uart10) is a PL011. Its clock is
// set by the firmware, and the device tree's value (9.216 MHz) gave a wrong baud
// rate on a Pi 5: clock 0 keeps the baud rate the firmware and U-Boot set up.
struct Board : Board_defaults
{
    static constexpr Cpu cpu[4] { { 0x000 }, { 0x100 }, { 0x200 }, { 0x300 } };
    static constexpr Tmr tmr[2] { { 0xa, 0x8 }, { 0xb, 0x8 } };
    static constexpr Gic gic[4] { { 0x107fff9000, 0x1000 }, { 0, 0 }, { 0x107fffa000, 0x2000 }, { 0x107fffc000, 0x2000 } };
    static constexpr Uart uart { Debug::Subtype::SERIAL_PL011, 0x107d001000, 0 };
};

#endif
