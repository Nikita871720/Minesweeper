add_executable(test_board
    ../src/Board.cpp
    test_board.cpp
)

# Добавляем include директории
target_include_directories(test_board PRIVATE
    ${CMAKE_SOURCE_DIR}/src
    ${doctest_SOURCE_DIR}        # <- путь к репозиторию doctest
)

target_link_libraries(test_board PRIVATE doctest::doctest)

enable_testing()
add_test(NAME test_board COMMAND test_board)
