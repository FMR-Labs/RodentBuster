# Sources de la pédale, partagées par le VST3 autonome et le board.
# Chemins calculés depuis CE fichier et normalisés (sans ".."), pour que
# deux pédales qui listent le même fichier FMR produisent la même chaîne.
get_filename_component(_FMR "${CMAKE_CURRENT_LIST_DIR}/../FMR_Library" ABSOLUTE)

list(APPEND PEDAL_SOURCES
  ${CMAKE_CURRENT_LIST_DIR}/RodentBusterDSP.cpp
  ${CMAKE_CURRENT_LIST_DIR}/RodentBusterGUI.cpp
  ${_FMR}/FMR_Lib/FMR_Neural.cpp
  ${_FMR}/FMR_Lib/FMR_DSP_float.cpp
  ${_FMR}/FMR_NeuralDrive/FMR_RodentBuster.cpp
  ${_FMR}/FMR_NeuralDrive/FMR_Boost.cpp)
  
if(MSVC)
  set_source_files_properties(${_FMR}/FMR_Lib/FMR_Neural.cpp PROPERTIES COMPILE_OPTIONS "/arch:AVX2;/fp:fast")
elseif(APPLE)
  set_source_files_properties(${_FMR}/FMR_Lib/FMR_Neural.cpp PROPERTIES COMPILE_OPTIONS "-ffast-math")
endif()