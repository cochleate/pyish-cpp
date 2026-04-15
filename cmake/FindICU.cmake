# cmake/FindICU.cmake
# ICU 74+ compatible (Homebrew Apple Silicon)

# Homebrew ICU path (most important!)
set(_icu_homebrew "/opt/homebrew/opt/icu4c")

# Find includes
find_path(ICU_INCLUDE_DIR NAMES unicode/uchar.h
    PATHS ${_icu_homebrew}/include
    NO_DEFAULT_PATH)

# Find libraries — use *all* naming variants and exact paths
find_library(ICU_DATA_LIBRARY
    NAMES icudata libicudata
          "${_icu_homebrew}/lib/libicudata.dylib"
    PATHS ${_icu_homebrew}/lib
    NO_DEFAULT_PATH)

find_library(ICU_UC_LIBRARY
    NAMES icuuc libicuuc
          "${_icu_homebrew}/lib/libicuuc.dylib"
    PATHS ${_icu_homebrew}/lib
    NO_DEFAULT_PATH)

find_library(ICU_I18N_LIBRARY
    NAMES icui18n libicui18n
          "${_icu_homebrew}/lib/libicui18n.dylib"
    PATHS ${_icu_homebrew}/lib
    NO_DEFAULT_PATH)

# Extract version
if(ICU_INCLUDE_DIR AND EXISTS "${ICU_INCLUDE_DIR}/unicode/uvernum.h")
    file(STRINGS "${ICU_INCLUDE_DIR}/unicode/uvernum.h" _ver_line
        REGEX "#define U_ICU_VERSION_MAJOR_NUM")
    string(REGEX REPLACE ".*U_ICU_VERSION_MAJOR_NUM ([0-9]+).*" "\\1" ICU_VERSION_MAJOR "${_ver_line}")
    set(ICU_VERSION "${ICU_VERSION_MAJOR}.0" CACHE STRING "ICU version")
endif()

# Create imported targets
if(ICU_UC_LIBRARY)
    add_library(ICU::uc SHARED IMPORTED)
    set_target_properties(ICU::uc PROPERTIES
        IMPORTED_LOCATION "${ICU_UC_LIBRARY}"
        INTERFACE_INCLUDE_DIRECTORIES "${ICU_INCLUDE_DIR}")
endif()

if(ICU_I18N_LIBRARY)
    add_library(ICU::i18n SHARED IMPORTED)
    set_target_properties(ICU::i18n PROPERTIES
        IMPORTED_LOCATION "${ICU_I18N_LIBRARY}"
        INTERFACE_INCLUDE_DIRECTORIES "${ICU_INCLUDE_DIR}")
endif()

# Set legacy vars
set(ICU_INCLUDE_DIRS "${ICU_INCLUDE_DIR}")
set(ICU_LIBRARIES "${ICU_UC_LIBRARY}" "${ICU_I18N_LIBRARY}" "${ICU_DATA_LIBRARY}")

# FindPackage logic
include(FindPackageHandleStandardArgs)
find_package_handle_standard_args(ICU
    REQUIRED_VARS ICU_INCLUDE_DIR ICU_UC_LIBRARY ICU_DATA_LIBRARY
    VERSION_VAR ICU_VERSION)

mark_as_advanced(ICU_INCLUDE_DIR ICU_UC_LIBRARY ICU_I18N_LIBRARY ICU_DATA_LIBRARY)