# Auto prevodník z Bluetooth do AUX
Pre staršie autá s rádiom nepodporujúcim Bluetooth. Narozdiel od FM Transmitterov,
ktoré sa tento problém snažia tiež riešiť, priame použitie AUX výstupu rádia, ktoré
tento prevodník umožňuje, zabezpečí kvalitnejší zvuk s minimálnym zarušením.

## Zoznam použitých súčiastok

### Moduly

| Ref | Part | Description | Package / Footprint | Datasheet |
|-----|------|-------------|---------------------|-----------|
| U1 | MAX9814 | Microphone amplifier module with AGC (connected via 5-pin JST XH) | JST XH 1x05, 2.50 mm, vertical | [PDF](https://datasheets.maximintegrated.com/en/ds/MAX9814.pdf) |
| U2 | PCM5102 | I2S DAC module (GY-PCM5102) | GY-PCM5102 | [PDF](http://www.ti.com/lit/ds/symlink/pcm5102.pdf) |
| U3 | ESP32 CP2102 | ESP32 38-pin development board with CP2102 USB-UART | ESP32 38-pin | n/a |

### Konektory

| Ref | Qty | Label | Description | Footprint |
|-----|-----|-------|-------------|-----------|
| J1 | 1 | GAIN SELECT | 3-pin header for MAX9814 gain selection | Pin header 1x03, 2.54 mm, vertical |
| J5 | 1 | AR SELECT | 3-pin header for MAX9814 attack/release ratio selection | Pin header 1x03, 2.54 mm, vertical |
| J2, J3, J4 | 3 | TLACIDLO (button) | Push button connectors | JST XH B2B-XH-AM, 1x02, 2.50 mm, vertical |
| J6 | 1 | NAPAJANIE (power) | Power input | JST XH S2B-XH-A, 1x02, 2.50 mm, horizontal |


<img width="1221" height="1211" alt="image" src="https://github.com/user-attachments/assets/b4db4f49-545e-478c-855b-ab1cd4a73df0" />
*Prevodník nainštalovaný v popolníku v Škode Felicia so starým rádiom Sony CDF-F5700*

<img width="2480" height="1748" alt="image" src="https://github.com/user-attachments/assets/4f9b6a55-8a65-4609-bbd3-abb3cb9baa80" />
