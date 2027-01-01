set(lib_SOURCES
    Utilities.cpp
    HostNameUtilities.cpp
)
set(lib_HEADER
    Utilities.h
    HostNameUtilities.h
)

add_library(LibPCT STATIC ${lib_SOURCES} ${lib_HEADRER})
add_library(PCT::LibPCT ALIAS LibPCT)

add_executable(PlatformCompatibilityTests
    main.cpp
    ${lib_HEADER}
)

target_link_libraries(PlatformCompatibilityTests PRIVATE
    PCT::LibPCT
)
if (NOT WIN32)
target_link_libraries(PlatformCompatibilityTests PRIVATE
    Boost::program_options
    Boost::headers
    ICU::uc
    ICU::i18n
    ICU::data
)
endif()

