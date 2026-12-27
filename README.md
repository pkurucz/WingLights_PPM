Based on Ed's code here (https://github.com/EAndocs/WingLights_PPM) and modified slightly to support the 4 led strip BlueFO.

~pk

## RC input protocols

> WARNING: The SBUS and CRSF decoder paths have not been tested on hardware.

The firmware retains PPM as the default. Select one protocol in `common.h`:

```cpp
#define RC_PROTOCOL RC_PROTOCOL_PPM
// or RC_PROTOCOL_SBUS
// or RC_PROTOCOL_CRSF
```

The ATmega32U4 Pro Micro uses pin 0 / RXI for serial protocols. It does not
expose a software UART-polarity setting. An inverted SBUS signal must therefore
pass through an external UART inverter before pin 0. Set `SBUS_INVERTED` to
describe the wiring for documentation and future firmware builds; both SBUS
configurations otherwise use 100000 baud, 8E2.

CRSF is RX-only: the firmware uses `Serial1` for receive and sends no CRSF
telemetry. Its nominal baud rate is 420000 baud. The ATmega32U4 UART has limited
baud-rate granularity, so receive accuracy must be verified on actual hardware.

PPM uses pin 15 and preserves the existing `pulseIn()` channel reader.
