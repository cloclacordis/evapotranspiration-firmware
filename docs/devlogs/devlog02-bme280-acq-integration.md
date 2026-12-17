# BME280 acquisition integration

## Implementation

- Added a platform-independent air-measurement batch/provider contract for temperature, relative humidity and pressure.  
- Added a Zephyr BME280 adapter using the Sensor Read/Decode API and a tested Q31-to-scaled-integer conversion.  
- Configured I2C1 on PB8/PB9 at 100 kHz; disabled CAN1 because it shares these pins.  
- Configured BME280 forced mode, 1x oversampling on all channels and the IIR filter off.  
- Modified pressure fallback using FAO-56 Eq. 7 and deployment elevation when measured pressure is unavailable.  
- Added host contract/conversion tests. Host builds continue to use simulated air measurements; wind and illuminance remain simulated on the target.

**Nota bene:** the current daily cycle is diagnostic; autonomous sampling/aggregation and persistent storage are not part of this change/sprint.

## Software verification

- Host build completed; CTest: **4/4 passed**.  
- ASan/UBSan build completed; CTest: **4/4 passed**.  
- FAO-56 test executable: **59 tests, 0 failures**.  
- Zephyr firmware built and flashed with OpenOCD.  
- Image memory usage: **82,048 B FLASH**, **11,040 B RAM**.  
- RTC UTC commissioning and hardware read-back verified; host/read-back difference reported as **0.4 s**.

## Hardware result (see update)

**Target:** NUCLEO-F446RE (STM32F446RE), Zephyr RTOS 4.5.0, BME280-M (see [`schematics`](https://www.hestore.hu/prod_10039068.html) below).

![](../assets/0201-bme280-m-schematics.jpg)

---

The BME280 does not acknowledge its I2C address.

**Main firmware.** Zephyr’s BME280 initialization reports `ID read failed: -5`; the application provider is unavailable.

![](../assets/0202-bme280-i2c-test-run.png)  
![](../assets/0203-bme280-i2c-probe.png)

---

**Standalone raw-I2C probe.** I2C1 reports ready, but `i2c_reg_read_byte(i2c1, 0x76, 0xD0, &chip_id)` returns `-5`; no chip ID is read.

![](../assets/0204-i2c-standalone-test-run.png)  
![](../assets/0205-i2c-standalone-probe.png)

---

Both PulseView captures show `START`, address `0x76` with write direction (wire byte `0xEC`), `NACK` and `STOP`. No register byte (`0xD0`) is transmitted after the address `NACK`.

It does not yet distinguish an I2C1/pin/wiring/electrical issue from a fault in the BME280 module or its level-shifter/power circuitry. The standalone I2C probe bypasses EvapoCore, the application adapter and the Zephyr BME280 sensor driver. The repeated address-phase `NACK` therefore does not point to the application-level logic.

## Hardware result update

The I2C issue was caused by poor physical contact: the Dupont jumper contacts were not firmly seated against the BME280-M module pins.

**Hardware validation:**

- BME280 acknowledged I2C address `0x76`.  
- Chip ID register `0xD0` was successfully read: `0x60` (BME280).  
- Software reset and subsequent status-register transactions completed successfully.  
- The Zephyr BME280 driver and application provider initialized successfully.  
- `RunDailyCycle` completed with `STATUS OK`.

![](../assets/0206-bme280-i2c-probe-1.png)  
![](../assets/0207-bme280-i2c-probe-2.png)

---

**Acquisition results:**

- Air temperature, relative humidity and atmospheric pressure were acquired from the physical sensor (`MEASURED`).  
- Wind speed and illuminance remain simulated.  
- The current ETo output is diagnostic and is not yet a validated daily result; autonomous acquisition and temporal aggregation are not implemented.

![](../assets/0208-daily-calculation-1.png)  
![](../assets/0209-daily-calculation-2.png)
