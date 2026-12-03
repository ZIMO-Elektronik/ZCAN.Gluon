add_executable(ZCAN_GluonTests main.c)
target_link_libraries(ZCAN_GluonTests PRIVATE ZCAN::Gluon)

if(CMAKE_C_COMPILER_ID MATCHES "GNU|Clang")
  target_common_warnings(ZCAN_GluonTests PRIVATE -Werror)
  target_common_errors(ZCAN_GluonTests PRIVATE)
endif()

add_test(NAME ZCAN_GluonTests COMMAND ZCAN_GluonTests)
