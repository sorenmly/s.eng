add_executable(engine_tests rendererwrapp_tests.cpp)

target_include_directories(engine_tests PRIVATE ../engine/src/rendering/)

target_link_libraries(engine_tests PRIVATE seng)
