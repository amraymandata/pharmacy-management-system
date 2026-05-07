cmake_minimum_required(VERSION 3.16)
project(pharmacy_management_system LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

set(SOURCES
    main.cpp
    src/database/customer.cpp
    src/database/medicine.cpp
    src/database/sales.cpp
    src/indexing/index.cpp
    src/indexing/addToPrimaryIndex.cpp
    src/indexing/AddToSecondaryIndex.cpp
    src/indexing/DeleteFromPrimaryandSecondary.cpp
    src/indexing/GetIDsByName.cpp
    src/indexing/GetOffset.cpp
    src/input_validation.cpp
    src/ui/MainWindow.cpp
    src/ui/AboutWindow.cpp
    src/ui/CashierWindow.cpp
    src/ui/InvoiceDialog.cpp
    src/ui/CashierService.cpp
    src/ui/AdminService.cpp
    src/ui/MedicineWindow.cpp
    src/ui/CustomerWindow.cpp
    src/ui/PharmacyTheme.cpp
    include/ui/MainWindow.h
    include/ui/AboutWindow.h
    include/ui/CashierWindow.h
    include/ui/InvoiceDialog.h
    include/ui/CashierService.h
    include/ui/AdminService.h
    include/ui/MedicineWindow.h
    include/ui/CustomerWindow.h
    include/ui/PharmacyTheme.h
)

add_executable(pharmacy_management_system ${SOURCES})

target_include_directories(pharmacy_management_system PRIVATE include include/ui)

target_link_libraries(pharmacy_management_system PRIVATE Qt6::Widgets)
