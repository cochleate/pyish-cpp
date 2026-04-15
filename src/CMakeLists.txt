 add_library(pycpp INTERFACE)
 target_include_directories(pycpp INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/../include)
 find_package(ICU REQUIRED COMPONENTS uc i18n)
 target_link_libraries(pycpp INTERFACE ICU::uc ICU::i18n)