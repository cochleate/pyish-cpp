 add_library(pyish INTERFACE)
 target_include_directories(pyish INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/../include)
 find_package(ICU REQUIRED COMPONENTS uc i18n)
 target_link_libraries(pyish INTERFACE ICU::uc ICU::i18n)