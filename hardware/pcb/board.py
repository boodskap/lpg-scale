"""LPG scale board for the wall unit's case. x and y are the case's own (as in case.part.txt)."""
import boardkit
from boardkit import Board, run
b = Board("lpg_scale", "LPG cylinder scale board",
          outline=[(-32.4, 41.7), (-31.2, 41.7, .5), (-31.2, 44.2), (-25.2, 44.2), (-25.2, 41.7, .5), (32.4, 41.7), (32.4, 70.7), (-32.4, 70.7)],
          radius=0.6, holes=[(29.6, 43.9, 2.2), (-21.0, 43.9, 2.2), (-20.2, 59.6, 2.2)],
          notes=["Pins as in lpg_scale.ino: D0 button, D6 HX711 data, D7 HX711 clock (HIGH = asleep, load cells off).",
                 "R4 to R7 limit the energy that can reach the load cells under the gas cylinder. Do not change or bridge them.",
                 "Nothing else may connect to the four lines between them and J2. AVDD is 1.25 V x (11k + 8.2k) / 8.2k = 2.93 V."])
b.core(xiao=(4.5, 57.0), wio=(23.1, 57.0), rot=0, d0="BUTTON", d6="SCALE_DATA", d7="SCALE_CLOCK")
b.battery(plug=(-29.2, 48.0), fet=(19.6, 64.2), res=(24.4, 64.2))
b.radio_caps(c10u=(19.6, 60.4), c100n=(24.4, 60.4))
B = "Push button"
b.jst("J3", "XH", 2, "BUTTON", {1: "BUTTON", 2: "GND"}, (-28.6, 66.4), 0, None, B)
B = "Load cells: only through these four resistors"
b.jst("J2", "XH", 4, "LOAD CELLS", {1: "CELL_E+", 2: "CELL_A+", 3: "CELL_A-", 4: "CELL_E-"}, (-15.4, 45.4), 0, {1: "E+", 2: "A+", 3: "A-", 4: "E-"}, B)
b.res("R4", "100R", {1: "CELL_E+", 2: "AVDD"}, (-16.6, 52.2), 90, "1206", B)
b.res("R5", "1k", {1: "CELL_A+", 2: "IN+"}, (-13.8, 52.2), 90, "1206", B)
b.res("R6", "1k", {1: "CELL_A-", 2: "IN-"}, (-11.0, 52.2), 90, "1206", B)
b.res("R7", "100R", {1: "CELL_E-", 2: "GND"}, (-8.2, 52.2), 90, "1206", B)
B = "Amplifier"
b.add("U3", "Analog_ADC:HX711", "Package_SO:SOIC-16_3.9x9.9mm_P1.27mm", "HX711",
      {1: "+3V3", 2: "REG_BASE", 3: "AVDD", 4: "REG_FB", 5: "GND", 6: "VREF", 7: "IN-", 8: "IN+", 9: "GND", 10: "GND", 11: "SCALE_CLOCK", 12: "SCALE_DATA", 13: None, 14: "GND", 15: "GND", 16: "+3V3"},
      (-11.4, 62.0), 0, "HX711", "Load cell amplifier, SOP-16, 3.9 mm wide body", B)
b.cap("C3", "100nF", {1: "IN+", 2: "IN-"}, (-12.4, 55.7), 0, block=B)
b.cap("C4", "100nF", {1: "VREF", 2: "GND"}, (-18.3, 63.8), 0, block=B)
b.cap("C7", "100nF", {1: "+3V3", 2: "GND"}, (-7.0, 69.0), 0, block=B)
B = "Supply of the load cells, off while the HX711 sleeps"
b.add("Q2", "Transistor_BJT:SS8550", "Package_TO_SOT_SMD:SOT-23", "SS8550", {1: "REG_BASE", 2: "+3V3", 3: "AVDD"}, (-19.4, 67.6), 0, "SS8550", "PNP transistor, SOT-23, pins 1 B, 2 E, 3 C", B)
b.res("R2", "11k", {1: "AVDD", 2: "REG_FB"}, (-25.0, 60.8), 0, block=B)
b.res("R3", "8.2k", {1: "REG_FB", 2: "GND"}, (-25.0, 58.0), 0, block=B)
b.cap("C5", "10uF", {1: "AVDD", 2: "GND"}, (-14.6, 69.0), 0, "0805", "X5R 10 V", B)
b.cap("C6", "100nF", {1: "AVDD", 2: "GND"}, (-25.0, 55.2), 0, block=B)

# KiCad can't see that Q2 feeds AVDD, because a transistor's pins count as passive. A power flag on AVDD tells it,
# as the shared kit does for GND.
_write = boardkit.write_schematic
def write_with_flag(b, folder):
    _write(b, folder)
    f = folder / f"{b.name}.kicad_sch"; t = f.read_text(); x, y = 20.32, 203.2; u = boardkit.uid
    font = "(effects (font (size 1.27 1.27))%s)"
    flag = (f'(symbol (lib_id "power:PWR_FLAG") (at {x} {y} 0) (unit 1) (exclude_from_sim no) (in_bom no) (on_board yes) (dnp no) (uuid "{u(b.name + "#FLG02")}")'
            f' (property "Reference" "#FLG02" (at {x} {y - 5} 0) {font % " (hide yes)"}) (property "Value" "PWR_FLAG" (at {x} {y - 4} 0) {font % ""})'
            f' (instances (project "{b.name}" (path "/{u(b.name)}" (reference "#FLG02") (unit 1)))))'
            f'(wire (pts (xy {x} {y}) (xy {x} {y + 2.54})) (stroke (width 0) (type default)) (uuid "{u(b.name + "wflag2")}"))'
            f'(label "AVDD" (at {x} {y + 2.54} 270) {font % " (justify right bottom)"} (uuid "{u(b.name + "lflag2")}"))\n')
    f.write_text(t.replace("(sheet_instances", flag + "(sheet_instances", 1))
boardkit.write_schematic = write_with_flag
run(b)
