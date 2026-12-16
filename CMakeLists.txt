cmake_minimum_required(VERSION 3.21)

project(SmartCare
    VERSION 0.1.0
    DESCRIPTION "Hospital Management and Appointment System"
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets Sql Charts)
find_package(OpenSSL REQUIRED)

add_executable(SmartCare
    src/main.cpp
    src/database/DatabaseManager.cpp
    src/gui/MainWindow.cpp
    src/models/User.cpp
    src/models/Admin.cpp
    src/models/Doctor.cpp
    src/models/Patient.cpp
    src/models/Department.cpp
    src/models/Appointment.cpp
    src/models/Schedule.cpp
    src/models/MedicalRecord.cpp
    src/models/Billing.cpp
    src/models/QueueManager.cpp
    src/repositories/UserRepository.cpp
    src/repositories/DepartmentRepository.cpp
    src/repositories/DoctorRepository.cpp
    src/repositories/PatientRepository.cpp
    src/repositories/AppointmentRepository.cpp
    src/repositories/BillingRepository.cpp
    src/repositories/MedicalRecordRepository.cpp
    src/utils/PasswordHasher.cpp
    src/services/Session.cpp
    src/services/AuthService.cpp
    src/gui/DepartmentManagement.cpp
    src/gui/DoctorManagement.cpp
    src/gui/PatientManagement.cpp
    src/gui/AppointmentManagement.cpp
    src/gui/ScheduleManagement.cpp
    src/repositories/ScheduleRepository.cpp
    src/gui/QueueManagement.cpp
    src/gui/MedicalRecordPage.cpp
    src/gui/BillingPage.cpp
    src/gui/ReportPage.cpp
    src/services/ReportService.cpp
)

target_include_directories(SmartCare PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_link_libraries(SmartCare PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets
    Qt6::Sql
    Qt6::Charts
    OpenSSL::Crypto
)

if(WIN32)
    set_target_properties(SmartCare PROPERTIES
        WIN32_EXECUTABLE TRUE
    )
endif()
