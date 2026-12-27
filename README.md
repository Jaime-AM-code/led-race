<h1 align="center">LED Race</h1>

<p align="center">
  <b>A bare-metal, event-driven LED racing game for ARM microcontrollers.</b><br>
  One portable C code base, two very different targets: Nordic nRF52840 (Cortex-M4) and NXP LPC2105 (ARM7TDMI).
</p>

<p align="center">
  <img alt="Language: C99" src="https://img.shields.io/badge/C99-00599C?logo=c&logoColor=white">
  <img alt="Architectures: Cortex-M4 and ARM7TDMI" src="https://img.shields.io/badge/ARM-Cortex--M4%20%7C%20ARM7TDMI-0091BD?logo=arm&logoColor=white">
  <img alt="Toolchain: Keil uVision 5" src="https://img.shields.io/badge/Keil-%C2%B5Vision%205-394049">
  <img alt="No RTOS" src="https://img.shields.io/badge/RTOS-none-lightgrey">
</p>

Up to four players race around an 80-pixel WS2812B LED strip. Every button press moves your car forward by one LED, and the first to complete the track wins.

The game is simple on purpose. The interesting part is underneath: a small event-driven runtime written from scratch, with no RTOS and no vendor drivers, that handles interrupts, software timers, button debouncing, LED streaming over DMA, low-power modes and watchdog recovery.

## Contents

- [Highlights](#highlights)
- [How to play](#how-to-play)
- [Architecture](#architecture)
- [Engineering notes](#engineering-notes)
- [Measurements](#measurements)
- [Hardware](#hardware)
- [Building](#building)
- [Project structure](#project-structure)
- [Credits](#credits)

## Highlights

- **Portable by design.** The game, runtime and drivers are shared. Only the HAL and the board definition change between targets.
- **Event-driven runtime.** Interrupts do the minimum and queue a timestamped event. A dispatcher delivers it to its subscribers in priority order.
- **Two WS2812B back ends, one interface.** SPI with EasyDMA on the nRF52840, or cycle-counted bit-banging on either target.
- **Low power.** The CPU sleeps whenever the queue is empty, and the system powers down after 20 seconds without a button press.
- **Fault recovery.** A watchdog of about 10 seconds resets the system if events stop being processed.
- **Safe concurrency.** Nested critical sections restore the interrupt state they found on entry.

## How to play

| Step | Action |
| --- | --- |
| Join | Hold your button for 2 seconds. Your car appears on the first LED. |
| Start | Once two players have joined, the race starts after 5 seconds. Each new player restarts that wait. The strip then lights up white for 1 second. |
| Race | Press your button to move forward one LED. |
| Quit | Hold your button for 2 seconds during the race. If only one player is left, that player wins. |
| Win | Complete the track. The whole strip shows the winner's colour for 3 seconds and a new game begins. |

Players are red, blue, green and yellow. When two cars share an LED, it turns white.

## Architecture

Each layer has a prefix, and hardware access is confined to the HAL.

```mermaid
flowchart TB
    subgraph APP["Application"]
        game["leds_race<br/>game state machine"]
    end
    subgraph RT["Runtime and services"]
        ge["rt_GE<br/>event dispatcher"]
        fifo["rt_fifo<br/>event queue"]
        alarm["svc_alarma<br/>software timers"]
        color["svc_colores<br/>palette and brightness"]
        diag["svc_Diagnostico<br/>svc_estadisticas"]
    end
    subgraph DRV["Drivers, shared by both targets"]
        btn["drv_botones<br/>debouncing"]
        ws["drv_ws2812"]
        time["drv_tiempo"]
        misc["drv_consumo, drv_watchdog,<br/>drv_concurrencia, drv_monitor"]
    end
    subgraph HAL["HAL, one implementation per target"]
        nrf["nRF52840<br/>GPIOTE, TIMER, SPIM3 + EasyDMA, WDT, POWER"]
        lpc["LPC2105<br/>EINT, VIC, Timer, WDT, PCON"]
    end
    APP --> RT --> DRV --> HAL
```

### Life of a button press

```mermaid
sequenceDiagram
    participant HW as Button IRQ
    participant B as drv_botones
    participant Q as rt_fifo
    participant D as rt_GE
    participant G as leds_race
    HW->>B: falling edge
    B->>Q: queue event with timestamp
    B->>B: mask this button, start debounce timer
    Note over D: CPU wakes from sleep
    D->>Q: take next event
    D->>G: call subscribers by priority
    G->>G: move car, repainted every 60 ms
```

### Game state machine

```mermaid
stateDiagram-v2
    [*] --> Startup
    Startup --> WaitingForPlayers: 2 s
    WaitingForPlayers --> Countdown: 2 or more players, 5 s
    Countdown --> Race: 1 s
    Race --> Finished: finish line reached
    Race --> Finished: one player left
    Finished --> WaitingForPlayers: 3 s
```

Detailed diagrams, in Spanish: [module relationships](docs/relacion_modulos.svg), [game state machine](docs/aut_led_race.svg) and [button debouncing](docs/aut_botones.svg).

## Engineering notes

**Driving WS2812B LEDs over SPI.** The strip uses a one-wire protocol in which the pulse width encodes each bit. At 4 Mbit/s an SPI bit lasts 250 ns, so every LED bit is sent as four SPI bits: `1110` for a one and `1000` for a zero. A full 80-LED frame becomes a 960-byte buffer that EasyDMA sends in about 1.9 ms with no CPU work.

**Bit-banging as the alternative.** The same frame can be produced by toggling a GPIO with hand-counted `NOP` sequences. It needs a third of the buffer, but the CPU is busy and interrupts are masked for the whole frame. The back end is chosen at compile time in the board header, and the application does not notice the change.

**Race conditions.** The event queue is written from both interrupt handlers and the main loop. Its indices are only touched inside short critical sections, which support nesting and restore the previous interrupt state instead of always re-enabling interrupts.

**Software timers.** One hardware timer ticks every 10 ms and drives up to 16 one-shot or periodic alarms. Debouncing, long presses, game timeouts and the inactivity shutdown all use this service.

**Indexed colour.** The game paints palette indices, not RGB values. Global brightness is applied only when a frame is sent, so the original colours are never degraded.

**Overflow policy.** If the event queue fills up, the system raises a diagnostic pin and stops. The watchdog then resets it, so lost events never go unnoticed.

## Measurements

Current drawn on the nRF52840 DK during three play sessions with each back end:

| Session | SPI + EasyDMA, average | Bit-banging, average |
| --- | ---: | ---: |
| Normal race | 1.82 mA | 1.84 mA |
| Race with a player quitting | 1.82 mA | 1.83 mA |
| Race followed by shutdown | 1.77 mA | 1.83 mA |

Average current is almost the same, because the CPU sleeps most of the time in both cases. The difference is in the peaks while racing: about 4 mA with EasyDMA and about 6 mA with bit-banging. Sessions were played by hand, so they are not identical in length or activity.

<table>
  <tr>
    <th>SPI + EasyDMA</th>
    <th>Bit-banging</th>
  </tr>
  <tr>
    <td><img src="docs/img/spi_1_normal.png" alt="Current trace of a race using SPI and EasyDMA, with peaks near 4 mA"></td>
    <td><img src="docs/img/bitbang_1_normal.png" alt="Current trace of a race using bit-banging, with peaks near 6 mA"></td>
  </tr>
</table>

Memory footprint, compiled with Arm Compiler 5 at `-O3`:

| Target | Flash | RAM |
| --- | ---: | ---: |
| nRF52840 | 8.0 KB | 21.2 KB, of which 16 KB are reserved for stack and heap |
| LPC2105 | 10.3 KB | 6.6 KB |

## Hardware

| | nRF52840 DK (PCA10056) | LPC2105 |
| --- | --- | --- |
| Core | Cortex-M4 at 64 MHz | ARM7TDMI at 60 MHz |
| Runs on | Real board | Keil µVision simulator |
| Players | 4 | 3 |
| Buttons | P0.11, P0.12, P0.24, P0.25 | P0.14, P0.15, P0.16 |
| LED strip data | P0.04 | P0.25 |
| LED back end | SPI + EasyDMA (default) or bit-banging | Bit-banging |
| Diagnostic outputs | P0.28 to P0.31 | P0.28 to P0.31 |

On the nRF52840 DK, press Button 2 to wake the system after it powers down.

## Building

### Requirements

- Keil µVision 5 with Arm Compiler 5 (projects were last built with 5.06 update 6)
- `NordicSemiconductor.nRF_DeviceFamilyPack` 8.44.1 for the nRF52840
- Keil legacy support for ARM7 devices for the LPC2105

### Steps

1. Clone the repository and open `blink.uvmpw`, which contains both projects.
2. Set the project you want as active.
3. Build with <kbd>F7</kbd>.
4. For the nRF52840, select the J-Link debugger and download with <kbd>F8</kbd>. For the LPC2105, select the simulator and start a debug session with <kbd>Ctrl</kbd>+<kbd>F5</kbd>.

> [!IMPORTANT]
> The LPC2105 project needs `lpc/src_lpc/Startup.s`. It is Keil proprietary code, so it is not distributed here. Copy the LPC2100 `Startup.s` supplied with your Keil installation to that path and set the supervisor stack (`SVC_Stack_Size`) to `0x400`. The nRF52840 project does not need this step.

Source comments are written in Spanish and encoded in UTF-8. If accents look wrong in µVision, change the encoding in *Edit > Configuration > Editor*.

### Configuration

| Option | File | Effect |
| --- | --- | --- |
| `WS2812_SPI_DMA` | `nrf/src_nrf/board_nrf52840dk.h` | Selects SPI + EasyDMA. Remove it to use bit-banging. |
| `NUM_LEDS_TIRA` | `src/drv_ws2812.h` | Number of LEDs on the track. |
| `DEBUG` | `src/svc_estadisticas.h` | Records peak queue use, active alarms and event totals. |
| `TEST` | `src/Pruebas.h` | Replaces the game with the hardware checks in `src/Pruebas.c`. Uncomment one in `main.c`. |

## Project structure

```text
.
├── blink.uvmpw        Keil workspace with both projects
├── src/               Shared code: game, runtime, services, drivers, HAL interfaces
├── nrf/
│   ├── src_nrf/       nRF52840 HAL and board definitions
│   └── keil/          nRF52840 project and device startup files
├── lpc/
│   ├── src_lpc/       LPC2105 HAL and board definitions
│   └── keil/          LPC2105 project
└── docs/              Diagrams and current measurements
```

## Credits

Developed by **Jaime Aranda** ([@Jaime-AM-code](https://github.com/Jaime-AM-code)) and **Adrián Almerge** for the *Proyecto Hardware* course of the Bachelor's Degree in Computer Engineering at the University of Zaragoza.

The project assignment, the initial project template and some of the board definition files were provided by the course staff. Files under `nrf/keil/RTE` belong to Arm and Nordic Semiconductor and keep their original licences.

No open source licence has been granted for the rest of the code. Please contact the authors before reusing it.
