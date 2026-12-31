set(out "// Genere par CMake, ne pas modifier\n")
foreach(pair
    "kKnob|img/Sercan_Moog_Knob.png"
    "kSwitch|img/switch_metal_3positions_vertical_V2.png"
    "kFootSw|img/footsw.png"
    "kBoitier|img/Boitier2.png"
    "kRodentBuster|img/RodentBuster2.png")
  string(REPLACE "|" ";" pair "${pair}")
  list(GET pair 0 sym)
  list(GET pair 1 file)
  file(READ "${CMAKE_CURRENT_LIST_DIR}/../FMR_Library/${file}" hex HEX)
  string(REGEX REPLACE "([0-9a-f][0-9a-f])" "0x\\1," bytes "${hex}")
  string(APPEND out "static const unsigned char ${sym}[] = {${bytes}};\n")
endforeach()
file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/mac_assets.h" "${out}")
