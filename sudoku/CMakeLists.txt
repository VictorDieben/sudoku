

cmake_minimum_required (VERSION 3.13)


# message("SudokuLib source dir: ${CMAKE_CURRENT_SOURCE_DIR}")

add_library(SudokuLib
    "include/sudoku/sudoku.h" 
    "src/sudoku/sudoku.cpp"  
)

target_include_directories(SudokuLib
  PUBLIC
  ${CMAKE_CURRENT_SOURCE_DIR}/include 
)


target_compile_features(SudokuLib PUBLIC cxx_std_20)

add_library(${PROJECT_NAMESPACE}::SudokuLib ALIAS SudokuLib)
