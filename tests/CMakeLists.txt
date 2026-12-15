macro(add_hain_test name)
  add_executable(${name}.out ${name}.cpp)
  target_link_libraries(${name}.out PRIVATE Hain::hain)
  # keep assert() active in Release builds
  target_compile_options(${name}.out PRIVATE -UNDEBUG)
  add_test(NAME ${name} COMMAND ${name}.out)
endmacro()

add_hain_test(test_ClusterTree)
