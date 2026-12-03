add_executable(ZCAN_GluonTests main.c)
target_link_libraries(ZCAN_GluonTests PRIVATE ZCAN::Gluon)

if(CMAKE_C_COMPILER_ID MATCHES "GNU|Clang")
  target_compile_options(ZCAN_GluonTests PRIVATE -Wall -Wextra -pedantic -Werror)
endif()

add_test(NAME ZCAN_GluonTests COMMAND ZCAN_GluonTests)
