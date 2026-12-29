file(GLOB_RECURSE TEST_SOURCES_CPP CONFIGURE_DEPENDS
    ${CMAKE_CURRENT_SOURCE_DIR}/*.cpp
)

file(GLOB_RECURSE TEST_HEADERS CONFIGURE_DEPENDS
    ${CMAKE_CURRENT_SOURCE_DIR}/*.h
    ${CMAKE_CURRENT_SOURCE_DIR}/*.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/*.inl
)

file(GLOB_RECURSE AFTERMATH_HEADERS
    ${CMAKE_SOURCE_DIR}/include/*.h
    ${CMAKE_SOURCE_DIR}/include/*.inl
)

add_executable(AfterMathTests
    ${TEST_SOURCES_CPP}
    ${TEST_HEADERS}
    ${AFTERMATH_HEADERS}
)

option(AFTERMATH_FORCE_SCALAR "Force scalar SIMD backend (disables SSE/NEON)" OFF)

if(AFTERMATH_FORCE_SCALAR)
    add_compile_definitions(AFTERMATH_FORCE_SCALAR)
endif()

target_link_libraries(AfterMathTests PRIVATE AfterMath)

string(TOLOWER "${CMAKE_SYSTEM_PROCESSOR}" _aftermath_proc_lower)

if(_aftermath_proc_lower MATCHES "^(x86_64|amd64|x86|i[3-6]86)$")
    if(MSVC)
        target_compile_options(AfterMathTests PRIVATE /arch:AVX)
    else()
        target_compile_options(AfterMathTests PRIVATE -msse4.2)
    endif()
endif()

target_compile_features(AfterMathTests PRIVATE cxx_std_20)

set_source_files_properties(
    ${TEST_HEADERS}
    ${AFTERMATH_HEADERS}
    PROPERTIES HEADER_FILE_ONLY TRUE
)

source_group(TREE ${CMAKE_CURRENT_SOURCE_DIR} PREFIX "Tests" FILES ${TEST_SOURCES_CPP} ${TEST_HEADERS})
source_group(TREE ${CMAKE_SOURCE_DIR}/include PREFIX "AfterMath" FILES ${AFTERMATH_HEADERS})

enable_testing()
add_test(NAME AfterMathTests COMMAND AfterMathTests)
