cmake_minimum_required(VERSION 3.20)
project(curs)

set(CMAKE_CXX_STANDARD 17)

# OpenMP через Homebrew libomp
execute_process(
        COMMAND brew --prefix libomp
        OUTPUT_VARIABLE LIBOMP_PREFIX
        OUTPUT_STRIP_TRAILING_WHITESPACE
)

set(OpenMP_C_FLAGS "-Xpreprocessor -fopenmp -I${LIBOMP_PREFIX}/include")
set(OpenMP_CXX_FLAGS "-Xpreprocessor -fopenmp -I${LIBOMP_PREFIX}/include")
set(OpenMP_C_LIB_NAMES "omp")
set(OpenMP_CXX_LIB_NAMES "omp")
set(OpenMP_omp_LIBRARY "${LIBOMP_PREFIX}/lib/libomp.dylib")

find_package(OpenMP REQUIRED)

# MySQL Connector/C++ через Homebrew
execute_process(
        COMMAND brew --prefix mysql-connector-c++
        OUTPUT_VARIABLE MYSQL_CONNECTOR_PREFIX
        OUTPUT_STRIP_TRAILING_WHITESPACE
)

add_executable(curs main.cpp)

target_include_directories(curs PRIVATE
        ${MYSQL_CONNECTOR_PREFIX}/include
)

target_link_libraries(curs
        OpenMP::OpenMP_CXX
        ${MYSQL_CONNECTOR_PREFIX}/lib/libmysqlcppconnx.dylib
)
