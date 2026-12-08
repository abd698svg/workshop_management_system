# Distributed under the OSI-approved BSD 3-Clause License.  See accompanying
# file Copyright.txt or https://cmake.org/licensing for details.

cmake_minimum_required(VERSION 3.5)

file(MAKE_DIRECTORY
  "/home/abdalghani/Desktop/workshop_management_system/build/_deps/sqlitecpp-src"
  "/home/abdalghani/Desktop/workshop_management_system/build/_deps/sqlitecpp-build"
  "/home/abdalghani/Desktop/workshop_management_system/build/_deps/sqlitecpp-subbuild/sqlitecpp-populate-prefix"
  "/home/abdalghani/Desktop/workshop_management_system/build/_deps/sqlitecpp-subbuild/sqlitecpp-populate-prefix/tmp"
  "/home/abdalghani/Desktop/workshop_management_system/build/_deps/sqlitecpp-subbuild/sqlitecpp-populate-prefix/src/sqlitecpp-populate-stamp"
  "/home/abdalghani/Desktop/workshop_management_system/build/_deps/sqlitecpp-subbuild/sqlitecpp-populate-prefix/src"
  "/home/abdalghani/Desktop/workshop_management_system/build/_deps/sqlitecpp-subbuild/sqlitecpp-populate-prefix/src/sqlitecpp-populate-stamp"
)

set(configSubDirs )
foreach(subDir IN LISTS configSubDirs)
    file(MAKE_DIRECTORY "/home/abdalghani/Desktop/workshop_management_system/build/_deps/sqlitecpp-subbuild/sqlitecpp-populate-prefix/src/sqlitecpp-populate-stamp/${subDir}")
endforeach()
if(cfgdir)
  file(MAKE_DIRECTORY "/home/abdalghani/Desktop/workshop_management_system/build/_deps/sqlitecpp-subbuild/sqlitecpp-populate-prefix/src/sqlitecpp-populate-stamp${cfgdir}") # cfgdir has leading slash
endif()
