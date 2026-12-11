add_executable(ORBIT orbit.cpp)
target_include_directories(ORBIT PUBLIC ${CMAKE_SOURCE_DIR}/include)

target_compile_features(ORBIT PUBLIC cxx_std_17)
set_target_properties(ORBIT PROPERTIES CXX_STANDARD_REQUIRED ON CXX_EXTENSIONS OFF)