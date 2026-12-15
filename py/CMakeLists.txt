pybind11_add_module(hain MODULE hain.cpp)
target_link_libraries(hain PRIVATE Hain::hain)

# used by pip (scikit-build-core); inert for a standalone build
install(TARGETS hain LIBRARY DESTINATION .)

# Standalone build: copy the example notebooks next to the built module
if(NOT SKBUILD)
  foreach(nb
  )
    add_custom_command(TARGET hain POST_BUILD
      COMMAND ${CMAKE_COMMAND} -E copy
              ${CMAKE_CURRENT_SOURCE_DIR}/${nb}
              ${CMAKE_CURRENT_BINARY_DIR}/${nb}
    )
  endforeach()
endif()
