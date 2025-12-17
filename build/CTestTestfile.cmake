# CMake generated Testfile for 
# Source directory: /workspaces/OOP_7
# Build directory: /workspaces/OOP_7/build
# 
# This file includes the relevant testing commands required for 
# testing this directory and lists subdirectories to be tested as well.
add_test(MyProjectTests "/workspaces/OOP_7/build/tests")
set_tests_properties(MyProjectTests PROPERTIES  _BACKTRACE_TRIPLES "/workspaces/OOP_7/CMakeLists.txt;60;add_test;/workspaces/OOP_7/CMakeLists.txt;0;")
subdirs("_deps/googletest-build")
