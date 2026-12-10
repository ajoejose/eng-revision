# One self-checking program per C++ page. Each prints what it demonstrates and
# exits non-zero if an expectation fails, so `ctest` doubles as a regression test.
#
#   cmake -B build -DLAB_SANITIZE=address,undefined   # ASan + UBSan
#   cmake -B build-tsan -DLAB_SANITIZE=thread         # TSan for 10_/11_ labs
set(LAB_SANITIZE "" CACHE STRING "comma-separated -fsanitize list for the C++ labs")
find_package(Threads REQUIRED)
# atomic<T> for large T and is_lock_free() call into libatomic on GCC/Clang.
find_library(LIBATOMIC NAMES atomic libatomic.so.1)

file(GLOB CPP_LABS CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/[0-9][0-9]_*.cpp)
# Literate pages: 06-cpp/NN-*.cpp are both the notes and the lab (tools/literate.py
# generates the .md from them), so they build and run like any other lab.
file(GLOB CPP_PAGES CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/../../06-cpp/[0-9][0-9]-*.cpp)
foreach(src ${CPP_LABS} ${CPP_PAGES})
  get_filename_component(name ${src} NAME_WE)
  string(REPLACE "-" "_" name ${name})
  add_executable(cpp_${name} ${src})
  set_target_properties(cpp_${name} PROPERTIES CXX_STANDARD 23 CXX_STANDARD_REQUIRED ON)
  target_compile_options(cpp_${name} PRIVATE -Wall -Wextra -O2 -g)
  target_link_libraries(cpp_${name} PRIVATE Threads::Threads)
  if(LIBATOMIC)
    target_link_libraries(cpp_${name} PRIVATE ${LIBATOMIC})
  endif()
  if(LAB_SANITIZE)
    target_compile_options(cpp_${name} PRIVATE -fsanitize=${LAB_SANITIZE} -fno-omit-frame-pointer)
    target_link_options(cpp_${name} PRIVATE -fsanitize=${LAB_SANITIZE})
  endif()
  add_test(NAME cpp_${name} COMMAND cpp_${name})
endforeach()
