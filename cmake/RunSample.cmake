# Runs EXE with INPUT on stdin and compares stdout with EXPECTED, ignoring
# trailing whitespace on each line and at the end of the output.
execute_process(
  COMMAND ${EXE}
  INPUT_FILE ${INPUT}
  OUTPUT_VARIABLE actual
  ERROR_VARIABLE stderr_text
  RESULT_VARIABLE code)

if(NOT code EQUAL 0)
  message(FATAL_ERROR "Program exited with code ${code}\n${stderr_text}")
endif()

file(READ ${EXPECTED} expected)

function(normalize in out)
  string(REGEX REPLACE "[ \t\r]+\n" "\n" tmp "${in}")
  string(STRIP "${tmp}" tmp)
  set(${out} "${tmp}" PARENT_SCOPE)
endfunction()

normalize("${actual}" actual_n)
normalize("${expected}" expected_n)

if(NOT actual_n STREQUAL expected_n)
  message(FATAL_ERROR "Wrong answer for ${INPUT}\n--- expected ---\n${expected_n}\n--- actual ---\n${actual_n}")
endif()
message(STATUS "OK ${INPUT}")
