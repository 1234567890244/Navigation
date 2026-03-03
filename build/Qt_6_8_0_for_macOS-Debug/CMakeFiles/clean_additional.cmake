# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "Debug")
  file(REMOVE_RECURSE
  "CMakeFiles/Navigation_autogen.dir/AutogenUsed.txt"
  "CMakeFiles/Navigation_autogen.dir/ParseCache.txt"
  "Navigation_autogen"
  )
endif()
