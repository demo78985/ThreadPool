add_executable(
        ThreadPoolExample
        main.cpp
)

target_link_libraries(
        ThreadPoolExample
        PRIVATE
            ThreadPool
)

target_compile_options(
        ThreadPoolExample PRIVATE
        -Wall
        -Wextra
        -Wpedantic
)