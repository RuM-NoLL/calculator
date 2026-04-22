# cmake_minimum_required(VERSION 3.10)
# project(EquationSolver)

# set(CMAKE_CXX_STANDARD 11)

# # Добавляем исполняемый файл из всех исходников
# add_executable(calculator.h 
#     main.cpp 
#     calculator.cpp 
#     qa_tests.cpp
# )

# # Для Windows
# if(WIN32)
#     target_compile_definitions(calculator PRIVATE _USE_MATH_DEFINES)
# endif()

# CMakeList.txt: проект CMake для calculator; включите исходный код и определения,
# укажите здесь логику для конкретного проекта.
#

# Добавьте источник в исполняемый файл этого проекта.
add_executable (calculator "calculator.cpp" "calculator.h" "test_calc.cpp" "main.cpp")

if (CMAKE_VERSION VERSION_GREATER 3.12)
  set_property(TARGET calculator PROPERTY CXX_STANDARD 20)
endif()

# TODO: Добавьте тесты и целевые объекты, если это необходимо.

# Для Windows
if(WIN32)
    target_compile_definitions(calculator PRIVATE _USE_MATH_DEFINES)
endif()