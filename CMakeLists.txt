cmake_minimum_required(VERSION 3.14)
project(WorkshopApp CXX)

set(CMAKE_CXX_STANDARD 17)

# 1. Find wxWidgets components used across your screens
find_package(wxWidgets REQUIRED COMPONENTS core base)
include(${wxWidgets_USE_FILE})

# 2. Automatically Fetch and Include SQLiteCpp & SQLite3
include(FetchContent)
FetchContent_Declare(
    SQLiteCpp
    GIT_REPOSITORY https://github.com/SRombauts/SQLiteCpp.git
    GIT_TAG 3.3.0
)
FetchContent_MakeAvailable(SQLiteCpp)

# 3. Define Executable target with all separate source files
add_executable(WorkshopApp 
    WorkshopApp.h
    WorkshopApp.cpp
    DashboardView.cpp
    InventoryView.cpp
    CRMView.cpp
    OrdersView.cpp
    BillingView.cpp
    ReportsView.cpp
    Dialogs.cpp
)

# 4. Link Libraries
target_link_libraries(WorkshopApp 
    PRIVATE 
    ${wxWidgets_LIBRARIES}
    SQLiteCpp
    sqlite3
)

# Windows Subsystem flags (hides command prompt window on launch for Windows builds)
if(WIN32)
    target_link_options(WorkshopApp PRIVATE -mwindows)
    target_compile_definitions(WorkshopApp PRIVATE _UNICODE UNICODE)
endif()
