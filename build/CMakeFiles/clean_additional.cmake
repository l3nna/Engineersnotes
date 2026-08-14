# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "Debug")
  file(REMOVE_RECURSE
  "CMakeFiles\\EngineerNotebook_autogen.dir\\AutogenUsed.txt"
  "CMakeFiles\\EngineerNotebook_autogen.dir\\ParseCache.txt"
  "EngineerNotebook_autogen"
  )
endif()
