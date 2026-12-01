add_executable(engine_tests rendererwrapp_tests.cpp)

target_include_directories(engine_tests PRIVATE ../engine/src/Renderer)

target_link_libraries(engine_tests PRIVATE seng)
