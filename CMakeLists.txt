cmake_minimum_required(VERSION 3.16)
project(SfmlTest CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# REQUIRED : Configure échoue avec un message clair si SFML n'est pas trouvé
find_package(SFML 2.5 COMPONENTS graphics window system REQUIRED)

add_executable(sfml_test class/main.cpp)
target_link_libraries(sfml_test PRIVATE sfml-graphics sfml-window sfml-system)

# Windows : copie les DLL SFML à côté de l'exécutable après chaque build,
# pour pouvoir lancer le .exe par double-clic
if(WIN32)
  add_custom_command(TARGET sfml_test POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
      $<TARGET_FILE:sfml-graphics>
      $<TARGET_FILE:sfml-window>
      $<TARGET_FILE:sfml-system>
      $<TARGET_FILE_DIR:sfml_test>)
endif()