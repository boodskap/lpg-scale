# LPG Scale

Shows how many days of cooking gas are left, so that you can book the next cylinder in time. Four small pads under the cylinder weigh it, and a unit on the wall sends the result by LoRa to a [home receiver](https://github.com/boodskap/lora-receiver) or to a LoRaWAN gateway. The receiver can pass the readings on to [Boodskap](https://boodskap.io), an IoT platform.

![A 14.2 kg cylinder on the scale, with the wall unit beside it](docs/images/in_use.png)

![Top and bottom of the circuit board](docs/images/pcb.png)

![The board with the radio boards on it](docs/images/pcb_assembled.png)

*The wall unit is drawn close to fit the picture. In use it hangs at least 1 m away from the cylinder.*

> [!WARNING]
> **This is not a gas leak alarm.** It only weighs. If you smell gas, do not touch any switch, this unit or its battery included. Close the cylinder's valve if you can, open the windows, go outside and call your gas company. In India the LPG emergency number is 1906.

> [!NOTE]
> This is an open-source prototype, shared for you to build, learn from and improve. The programs are tested on a computer, and trying them on real boards is the next step. Please review the design for your own needs and use it at your own discretion. If you build one, we'd love to hear how it goes.
>
> **This product works with mains power or safety. Have a qualified person check it before use, and don't rely on it as your only protection.** Nothing here is certified for use near gas. Have the place where you put it checked too.

## What it does

- **Days left, gas left in kg and in percent.** It learns how much your home uses in a day.
- **Notices a new cylinder by itself** and works out its empty weight, which differs from cylinder to cylinder.
- **Only load cells and wire under the cylinder.** The battery and the radio are on the wall, away from where leaked gas would collect.
- **Long battery life, and easy charging.** The battery pack snaps out and charges from any USB-A charger with a USB-C cable, in another room.
- **Home receiver or LoRaWAN,** and you can switch it later without opening it.

There is no solar panel. In a kitchen it would give far less than the scale needs.

```mermaid
flowchart LR
  A[Four load cells under the cylinder] -- thin cable --> W[Wall unit]
  W -- LoRa --> R[Home receiver]
  W -- LoRaWAN --> G[Gateway and network server]
  R --> D[Display and web page]
  R -- home Wi-Fi --> S[Boodskap]
  G --> S
```

## Contents

[Where to put it](#where-to-put-it) · [How it fits together](#how-it-fits-together) · [Parts and cost](#parts-and-cost) · [Printing](#printing) · [Wiring](#wiring) · [Circuit board](#circuit-board) · [Loading the firmware](#loading-the-firmware) · [Assembly](#assembly) · [Setting it up](#setting-it-up) · [LoRaWAN](#using-a-lorawan-gateway) · [Limits and cautions](#limits-and-cautions) · [Packaging](#packaging)

## Where to put it

LPG is heavier than air, so gas that leaks out collects near the floor, which is where the scale stands. That decides the whole design.

![The wall unit is at least 1 m to the side of the cylinder and 1.5 m above the floor](docs/images/placement.png)

- **Wall unit:** at least 1.5 m above the floor **and** at least 1 m to the side of the cylinder. Never in the cylinder's cupboard. Keep it away from the stove's heat and from the sink.
- **Under the cylinder:** nothing but load cells and wire. Four resistors in the wall unit limit what can reach them. By our calculation that is at most about 21 mA and 22 mW, even if the wires touch each other and the battery's full voltage gets through. We chose this to stay under 25 mW. It is a design aim and has not been tested or certified.
- **Charging:** take the battery pack to another room.

The two distances follow [Jersey's LPG guidance](https://www.gov.je/SiteCollectionDocuments/Working%20in%20Jersey/ID%20Liquid%20Petroleum%20Gas%20Guidance%2020170815%20AM.pdf), which asks for special electrical fittings within 1.5 m vertically and 1 m horizontally of a cylinder. We did not find an Indian figure for homes, so ask your gas distributor.

## How it fits together

![Cutaway of the scale under a gas cylinder, with the wall unit's lid off](docs/images/cutaway.png)

*The wall unit is drawn close and low to fit the picture. It must hang at least 1.5 m above the floor and 1 m to the side of the cylinder.*

**The scale under the cylinder**

![Exploded view of the scale with every part named](docs/images/exploded.png)

**The unit on the wall**

![Exploded view of the wall unit with every part named](docs/images/exploded_wall_unit.png)

The pictures are drawn from the 3D model. Small details on the bought boards are simplified, and the screws, wires, antenna and resistors are left out.

## Parts and cost

About **₹2,650** for the electronics and the battery, plus about ₹1,170 for the printed parts and screws, before delivery. The [receiver](https://github.com/boodskap/lora-receiver#parts-and-cost) costs about ₹3,100 and serves many sensors. These are prices from Indian shops, seen in December 2026. The ones marked "est." are our estimates, and some items were out of stock, so check before you order.

| Part | Qty | About ₹ |
|---|---|---|
| Seeed XIAO nRF52840 with Wio-SX1262 kit, antenna included ([Robocraze](https://robocraze.com/products/seeed-studio-xiao-nrf52840-module-wio-sx1262-kit-for-meshtastic)) | 1 | 1,519 |
| 50 kg half-bridge load cell, 34 × 34 mm, three wires ([DNA Technology](https://www.dnatechindia.com/50-kg-half-bridge-load-cell-weight-sensor-strain-gauge-india.html), or cheaper at [Robocraze](https://robocraze.com/products/50kg-load-cell)) | 4 | 384 |
| HX711 load cell amplifier board ([ibots](https://ibots.in/?p=23808)) | 1 | 62 |
| LiPo cell 103450, 3.7 V 1800 mAh, with protection board, at most 50.5 mm long over everything ([Probots](https://probots.co.in/3-7v-1800mah-lipo-battery-103450-open-ended.html)) | 1 | 339 |
| TP4056 charger board, USB-C, with protection ([Robocraze](https://robocraze.com/products/tp4056-battery-charger-c-type-module-with-protection-1)). Or our own [board with a temperature sensor](https://github.com/boodskap/lora-receiver/tree/main/hardware/battery-pack-pcb), which stops charging when the cell is too hot or cold. Nobody has made or tested that one yet | 1 | 18 |
| Magnetic spring contact pair, 2-pin ([Probots](https://probots.co.in/2p-magnetic-spring-loaded-pogo-pin-male-female-connector-socket-2-54-mm-pitch-dip.html)) | 1 | 149 |
| Push button PBS-110, normally open, 7 mm thread ([FlyRobo](https://www.flyrobo.in/pbs-110-push-button-switch-press-through-green)) | 1 | 29 |
| 4-core shielded signal cable, up to 5.5 mm thick, 3 m | 1 | 120 (est.) |
| Resistors, 1/4 W: 100 Ω (2) and 1 kΩ (2) | 4 | 10 (est.) |
| PETG filament, about 1.1 kg | | 1,080 (est.) |
| Screws: M3 × 35 mm countersunk with nuts (4), M2.5 × 10 mm pan head (8), M2.5 × 8 mm pan head (3), M2.5 × 8 mm countersunk (4) | | 60 (est.) |
| Wall screws with plugs: 4 mm pan head (2) and 3.5 mm countersunk (2) | 4 | 20 (est.) |
| Neutral-cure silicone, cable ties, heat-shrink | | 50 (est.) |

> **The battery cell's length:** ask the shop for it or measure it before you buy several: many are 51 to 54 mm and do not fit. Never press, bend or fold a cell to make it fit. If yours is longer, take type 103048 (48 x 30 x 10 mm, about 1500 mAh) or 103040 (40 x 30 x 10 mm, 1200 mAh), also with a protection board. The battery then lasts about a sixth or a third less.

You also need a soldering iron and a multimeter. The [circuit board](#circuit-board) is another way to build the wall unit and has its own parts list.

## Printing

**Measure first.** Print [`00_fit_gauge_print_first.stl`](hardware/stl/00_fit_gauge_print_first.stl): a load cell should drop into the square, and the button's thread into the round hole. Then measure the outside of your cylinder's foot ring. The files fit rings of about 290 to 304 mm. We took 300 mm for a 14.2 kg cylinder from a published design study, not from the standard.

If something differs, change `ring_d`, `cell` or `cell_h` in [`arm.part.txt`](hardware/source/arm.part.txt). Smaller cylinders, such as the 5 kg one, need a smaller `ring_d`. The source files are in the Partdown language of Claude's 3D Builds. For other CAD programs there is [a STEP file](hardware/lpg_scale.step).

| File | Copies |
|---|---|
| `pad_and_arm_print_4`, `foot_print_4`, `stop_print_4` | 4 each |
| `hub`, `hub_lid` | 1 each |
| `case`, `lid`, `pack_shell`, `pack_cover` | 1 each |

PETG, 0.4 mm nozzle, 0.2 mm layers, no supports. Print the pads and arms, the hub and its lid, the feet and the stops **solid (100% infill)**, with 5 walls for the pads and arms and 4 for the rest. The parts of the wall unit need 4 walls and 30% infill, or 60% for `pack_cover`. The strength below only counts for solid prints. Do not use PLA: it slowly gives way under a constant load. The STL files already lie the right way up, and the three 3MF files hold all parts on plates for a 256 mm bed.

![The scale from below, without its feet](docs/images/scale_from_below.png)

## Wiring

Also as [a PDF](docs/wiring.pdf) for printing.

![Wiring diagram with every part named](docs/images/wiring.png)

| From | To |
|---|---|
| Load cell 1 white | Load cell 2 white |
| Load cell 2 black | Load cell 3 black |
| Load cell 3 white | Load cell 4 white |
| Load cell 4 black | Load cell 1 black |
| Load cell 1 red | HX711 E+, through 100 Ω |
| Load cell 2 red | HX711 A+, through 1 kΩ |
| Load cell 4 red | HX711 A−, through 1 kΩ |
| Load cell 3 red | HX711 E−, through 100 Ω |
| Cable shield | The E− wire, on the cable's side of its resistor. Leave it open at the scale. |
| HX711 VCC, GND, DT, SCK | XIAO 3V3, GND, D6, D7 |
| Push button | XIAO D0 and GND. Cut the D0 pin first, see below |
| Cell + and − | TP4056 B+ and B− |
| TP4056 OUT+ and OUT− | Contacts in the pack's cover |
| Contacts in the case | XIAO BAT+ and BAT− pads |

- The load cells are numbered around the circle, not across it.
- **Wire colours differ between makers.** Measure each cell: the pair with the highest resistance is "white" and "black", and the third wire is "red". If the weight does not rise evenly on all four pads, white and black are swapped on one cell.
- **Do not leave out the four resistors**, and keep them in the wall unit.
- On some HX711 boards E− is not joined to GND. Check with a meter, and join them if needed.
- Before you glue the magnetic contacts, check that plus meets plus and that the halves attract each other.
- **Cut the XIAO's D0 pin before you join the two boards.** D0 is the first pin on the left with the USB socket at the top. Cut it flush with its black strip, so that it does not enter the radio board, and solder the button's wire to D0 on the XIAO itself. By the maker's drawings, the radio board has its own button and a 10 kΩ resistor on D0, and holding that small button would also set the zero or forget the calibration.
- **Then check it with a meter,** with no battery and no USB: it must not show about 10 kΩ between D0 and 3V3.
- The BAT pads are under the XIAO. Solder them before the radio board covers them.

## Circuit board

The pictures of the board are [at the top of this page](#lpg-scale).

The board replaces the wiring above inside the wall unit: the resistors, the HX711 board and most of the loose wires. The radio boards are the same bought ones, and the program does not change. The wiring under the cylinder and in the battery pack stays as it is. The pictures of the radio boards are simplified.

> [!IMPORTANT]
> This board has been designed and checked on a computer only. Nobody has made or tested one. Have someone qualified review it before you order it, and above all the four resistors R4 to R7, which limit what can reach the gas cylinder.

**Try its shape on paper first.** Print the [paper template](hardware/pcb/fabrication/lpg_scale_paper_template.pdf) on A4 at 100 % ("Actual size"), check its rulers, stick it on card, cut it out and lay it in the printed case. It shows the outline, the screw holes and the height, not the circuit.

**What is different from the wired version**

- The HX711 is a single chip on the board, with the parts around it from its datasheet. It feeds the load cells with a steady 2.9 V, and switches them off between readings as before.
- The resistors to the load cells have the same values, so the limit of about 21 mA and 22 mW stays.
- A transistor protects the XIAO if the battery is connected the wrong way round. Check with a meter all the same.
- The radio board's own button and resistor on D0 are not connected, so there is no pin to cut.

**Files,** in [`hardware/pcb`](hardware/pcb): the KiCad 9 project, and in [`fabrication`](hardware/pcb/fabrication) the [Gerber files](hardware/pcb/fabrication/lpg_scale_gerbers.zip) for the board maker, the [parts list](hardware/pcb/fabrication/lpg_scale_parts_list.csv), the placement file, the [schematic](hardware/pcb/fabrication/lpg_scale_schematic.pdf) and the [assembly drawing](hardware/pcb/fabrication/lpg_scale_assembly_drawing.pdf). Order 2 layers, 1.6 mm, with a lead-free finish. The shop part numbers are left empty, because we could not check them.

| Plug | For |
|---|---|
| BATTERY, JST PH with 2 pins | The two wires from the contacts in the case. + and − are marked |
| LOAD CELLS, JST XH with 4 pins | The cable from the scale: E+ to red 1, A+ to red 2, A− to red 4, E− to red 3. The cable's shield goes to E− too |
| BUTTON, JST XH with 2 pins | The push button, either way round |

**Putting it together**

1. Solder the small parts, or have the board maker do it. Then solder the three sockets.
2. Solder a short stiff wire to each BAT pad under the XIAO, standing straight down. Put the XIAO on with the wires through the two inner holes, and check that they touch nothing else. Solder the 14 pins, then the two wires, and cut them short.
3. Solder two 1 × 7 pin rows for the LoRa board. Plug it on **face down, with its button at the end marked BUTTON**. The wrong way round puts the supply on the wrong pins. Fit the antenna.
4. Before the battery goes anywhere near, check with a meter that BAT+ and GND, 3V3 and GND, and 5V and GND are not joined.
5. Power it from USB first, without the battery, and load the program. Then check the battery's polarity with a meter and plug it in, without USB.
6. Put the case's two lower wall screws in first. Then the board goes onto the three posts in the case with **M2 × 5 mm screws**. A longer screw can come through the case's floor. Cut the pins under the board to 2 mm or less. Do all soldering before the battery is in the case.

The board fits the current case in a computer check. We could not confirm the height of the LoRa board's sockets (8.5 mm assumed), the thickness of the two radio boards (1.2 mm assumed) or the pin order of the SS8550 you buy (1 base, 2 emitter, 3 collector expected). Measure a kit before you order boards.

**To make this a product,** the next step is one board with its own certified radio module, and an expert's assessment of the circuit for use near gas.

## Loading the firmware

The program loads from the Arduino IDE over USB-C, with the lid off and away from the cylinder. **Fit the antenna before you power the radio.**

1. In Preferences, add this board address: `https://files.seeedstudio.com/arduino/package_seeeduino_boards_index.json`
2. In Boards Manager, install **Seeed nRF52 Boards**. In Library Manager, install **RadioLib 8.0.0**.
3. Open `firmware/lpg_scale`, choose **Seeed XIAO nRF52840**, and upload. If the port does not appear, press the reset button twice quickly.

**Then give it the key of your home.** Until then it speaks with a key that is published in this repository, so anybody could pose as your sensor. On the receiver's page, open **Add a sensor** and press **Show the line**. With the sensor on USB, open the Serial Monitor, with line ending "New Line", send that line, and close the Serial Monitor again. You can do this now, before you close the case.

## Assembly

![Cut through one pad: stop, pad, load cell and foot](docs/images/pad_cut.png)

These steps are for the hand-wired unit. With the [circuit board](#circuit-board), steps 1 and 7 are different, as described there.

1. Cut the XIAO's D0 pin and check it, as described under [Wiring](#wiring). Then test the electronics on the table.
2. Set a load cell into each pad with its bump facing down, and a dab of neutral-cure silicone at the corners. The middle must stay free to bend.
3. Stick a foot to each bump with a drop of silicone. The foot must not touch the pad's walls.
4. Lead the three wires through the window in the pad's wall and the channel under the arm to the hub and fix them with silicone. Join them in the hub, cover every joint with heat-shrink, and tie the cable down through the two slots.
5. Clamp the arms between hub and lid with the M3 screws. Screw the stops on with the M2.5 × 10 screws.

![The wall unit with its lid off](docs/images/wall_unit_open.png)

6. Screw the case to the wall with **all four screws**, and with the round cable hole facing down: two 4 mm pan head screws behind the pack, and two 3.5 mm countersunk ones at the ends of the lower bay. The lower two must go in now, because the electronics cover them. With the upper two alone, a pull at the lid can crack the case.
7. Fit the button. Lead the cable in from below and tie it inside, so that a pull does not reach the solder joints. Fix the radio to the floor of the bay with foam tape. The HX711 board lies on the small post in the middle of the bay: put foam tape of the same height, 2.5 mm, under its other end. Lay the antenna along the inside of the outer wall. Run the cable along the wall, where nobody trips on it.
8. Build the battery pack: cell, charger board and contacts in the shell, then the cover with three screws. Hold the cell with one strip of thin foam tape, because cells swell a little with age. If the pack bulges or its cover no longer sits flat, stop using it.
9. Put the lid on, then snap in the pack.

**To take the pack out,** press the button at its end toward the pack and lift that end.

## Setting it up

Set up the [receiver](https://github.com/boodskap/lora-receiver) first. The scale gets its own card on the receiver's web page.

1. **Tell it about the cylinder.** On the card's settings, enter the *empty weight* stamped on your cylinder, in grams (15.8 kg is 15800), and the *gas in a full one* (14200 for a 14.2 kg cylinder). Press the button on the wall unit until its light comes on, so that it fetches them.
2. **Set the zero.** With nothing on the scale, hold the button until the light turns green, about 5 seconds, and let go. Two green blinks mean that it worked.
3. **Calibrate.** Lower a **full, new** cylinder gently onto the four pads, inside the stops. Hold the button until the light turns green again, and let go. Four green blinks mean that it worked.
4. On the card, set a warning for when the days left fall below the time that a refill takes where you live, such as 7 days.

Five red blinks mean that it did not work: the cylinder moved, a wire is loose, or the cylinder was not full. The light shines through the lid, above the radio. After any press, the light can take 2 seconds to come on.

After that there is nothing to do. When you change the cylinder, the scale notices it at the next reading or two. A short press of the button makes it look at once, and it looks again 2 minutes later to be sure. To start all over, hold the button for 15 seconds until the light turns red, with the scale empty.

| Name | Meaning |
|---|---|
| `days_left` | Gas left divided by what you use in a day |
| `gas_left_kg` | Weight minus the empty weight |
| `level_percent` | 100 for a full cylinder |
| `weight_kg` | All that stands on the scale |
| `battery_mv`, `battery_low` | Its battery |

The first three are left out while no cylinder stands on it. The scale reports every 4 hours, which you can change (`period_s`). The days left start from 300 g a day and become your home's own figure over the first week or two.

**A new cylinder is taken to be full.** If you put on a part-used one, enter its stamped empty weight on the card.

The receiver can pass all this on to Boodskap. Its README says how.

## Using a LoRaWAN gateway

You need a gateway in range and a network server, such as The Things Stack or ChirpStack 4. The firmware is set to India's IN865 band.

1. Connect the scale by USB and open the Arduino IDE's Serial Monitor, with line ending "New Line". Type `show` to see its DevEUI. Register it as an OTAA device, Class A, LoRaWAN 1.0.4 with regional parameters RP002-1.0.4. Then type:
   ```
   joineui 0000000000000000
   appkey  <the 32 digits from the network server>
   link lorawan
   ```
   Close the Serial Monitor, and it restarts and joins. `help` lists all commands.
2. Paste [`lorawan/payload_formatter.js`](lorawan/payload_formatter.js) into the network server, for uplinks and downlinks.
3. Settings can be sent as JSON, such as `{"empty_weight_g": 15800, "full_gas_g": 14200}` or `{"period_minutes": 240}`. `{"link": "receiver"}` moves it back to the home receiver.

## Battery life

Our estimate is **a year or more, and about two years at best** from one charge, with a reading every 4 hours. It is worked out, not measured: about 0.4 mAh a day asleep, 0.1 mAh for the six reports, 0.1 mAh for the pack's own electronics, and about 1.2 mAh that the cell loses by itself, from about 1500 usable mAh. A weak radio link uses more. The receiver says when the pack needs charging.

## Limits and cautions

- **Strength.** Checked by simulation, not by a real test. We assumed solid PETG, a full cylinder of 32 kg, a ring that stands up to 5 mm off the middle of the load cells, and **50 °C all the time**. An Indian kitchen can pass 40 °C in summer, and the stove adds to that, so 50 °C leaves some room. Under a full cylinder that stands on only two pads for 10 years, every part keeps a factor of at least 2.1. Set down hard on a single pad, at twice its weight, the factor is at least 4.3. Time and heat together weaken plastic most, so these are estimates, and a poorly bonded print can be much weaker. The screws and a sideways knock against the stops were not simulated, and the feet were only calculated by hand.
- **The wall unit's case** was simulated too, at 40 °C: a pull of 20 N on the lid leaves a factor of 8 with all four wall screws, and a pull of 20 N on the battery pack leaves 2.9 at the latch. A poor print can break at that second pull. Print one pack first and try its latch.
- **Keep it cool and look at it.** Do not use the scale where it gets hotter than 50 °C, such as right beside an oven or a tandoor. Each time you change the cylinder, look for cracks, whitened plastic and bent arms, and stop using the scale if you find any.
- **Weight limit.** Made for a 14.2 kg cylinder, about 30 kg when full. The load cells are rated for 50 kg each. Do not stand on it, and lower the cylinder gently onto the pads, never onto an arm. The heavier 19 kg cylinder has not been checked.
- **Tips more easily.** On the four pads a full cylinder tips at about 20 degrees, compared with about 27 on the floor, by our calculation. Put it on a flat floor, against a wall and out of reach of small children. If the place is not firm, do not use the scale there.
- **Check the gas hose.** The cylinder stands 33 mm higher. The hose must not be stretched or bent sharply, and its fittings should be checked for leaks with soap water after you move the cylinder.
- **Look at the plastic** each time you change the cylinder. Replace any part with a crack or a bend, and keep the scale away from heat.
- **Accuracy.** Expect about 0.2 to 0.3 kg, or roughly one day. These load cells drift with temperature and under a constant load. Each new cylinder sets the empty weight afresh, which takes out most of that.
- **Floor cleaning.** The load cells are open below, 2.5 mm above the floor. Do not let water stand there.
- **Battery.** Charge the pack where you can see it, on a hard surface, at room temperature, and never near the cylinder or the stove. Do not use a swollen, dented or unprotected cell. Do not carry a loose pack with keys or coins, because its contacts are live. Some of these charger boards do not charge from a USB-C to USB-C cable.
- **Privacy.** Readings to the home receiver are signed, so they cannot be forged without your key, but they are not encrypted. LoRaWAN encrypts them.
- **Selling it** would need type approval for the radio, and expert advice on equipment used near gas.

## Packaging

![The open box from above, with the LPG cylinder scale and its parts in their thermocol pockets](docs/images/packaging_open.png)

A snug cardboard box, 405 x 400 x 90 mm inside, with pockets cut from flat thermocol (EPS) sheets. [`packaging`](packaging) has the cutting files, full-size paper patterns and a packing guide, with notes on sending the battery. It is a design: nothing has been cut or drop-tested yet.

## In this repository

| Folder | What is in it |
|---|---|
| [`firmware/lpg_scale`](firmware/lpg_scale) | The program. `lpg_scale.ino` and `gas_math.h` are about the scale. `sensor_node.h` and `sensor_link.h` are shared with other sensor products and come from the [receiver's repository](https://github.com/boodskap/lora-receiver) |
| [`lorawan`](lorawan) | Payload formatter for The Things Stack and ChirpStack |
| [`hardware`](hardware) | STL, 3MF, STEP and source files, and the circuit board in `pcb` |
| [`docs`](docs) | Wiring diagram and pictures |
| [`tests`](tests) | Checks that need no hardware: `tests/run.sh` |
| [`packaging`](packaging) | Cardboard box and thermocol insert: cutting files, paper patterns and the packing guide |

## License

[MIT](LICENSE). The program uses [RadioLib](https://github.com/jgromes/RadioLib), which has the MIT license too.
