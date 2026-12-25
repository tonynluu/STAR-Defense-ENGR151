# STAR Defense

An ESP32 prototype that sounds a buzzer and sends Blynk events when it detects
sound and vibration together, repeated vibration, or high temperature.

## Firmware

1. Install the ESP32 board package in Arduino IDE and select **ESP32 Dev Module**.
   Install **Blynk**, **DHT sensor library** by Adafruit, and **Adafruit Unified Sensor**.
2. In Blynk, create a template and device. Add the event codes `breakin_alert`
   and `heat_alert` to the template. Enable notifications for phone alerts.
3. In [the sketch folder](STAR_Defense_Code/initial_sketch/), copy
   [secrets.example.h](STAR_Defense_Code/initial_sketch/secrets.example.h) to
   `secrets.h`. Enter your template ID, template name, device auth token,
   Wi-Fi network name and password in the copy. Keep the example unchanged.
4. Open `initial_sketch.ino`, build and upload it. Set the Serial Monitor to
   **115200 baud** to see readings.

Git ignores `secrets.h` and compiled firmware. Both can contain credentials.

### Pin assignments in the sketch

| Component | Signal | ESP32 GPIO |
| --- | --- | ---: |
| KY-037 sound sensor | Analog output | 34 |
| SW-420 vibration sensor | Digital output | 27 |
| DHT11 temperature sensor | Data | 14 |
| Buzzer | Alarm output | 22 |

## Altium hardware

Open [STAR_DEFENSE.PrjPcb](STAR_DEFENSE_HW/STAR_DEFENSE.PrjPcb) in Altium Designer.
The active schematic is `Sheet1.SchDoc` and the board is `PCB1.PcbDoc`.
Keep both libraries with the project. Despite its name, `PCBLIB_NOT_NEEDED.PcbLib`
contains footprints used by the board. `Device_parts.SchLib` contains schematic symbols.

`CurcuitDiagramSheet.SchDoc` is a separate reference drawing that shows the
ESP32 module. It is outside the active project.

Altium history, logs, previews, project structure cache and generated outputs
are excluded from Git. If a footprint link points to the original computer,
relink it to the local PCB library. Validate the project and rerun design
rule checks before ordering boards.

## 3D model credits

The Altium board and footprint library include 3D models of the components.
The credits below cover those models. I also drew custom schematic symbols
for parts that needed them.

| Component | Model source and modifications |
| --- | --- |
| ESP32-DEVKITC-32D | [Espressif Systems development board on SnapEDA](https://www.snapeda.com/parts/ESP32-DEVKITC-32D/Espressif%20Systems/view-part/) |
| KY-037 sound sensor | I adapted the [original GrabCAD model](https://grabcad.com/library/ky-037-sound-sensor-1) in SolidWorks for this project. |
| SW-420 vibration sensor | The STEP file credits Eduardo Tafur Sueldo. |
| DHT11 temperature sensor | The STEP file credits quang. |
| Piezoelectric buzzer | Custom made |
