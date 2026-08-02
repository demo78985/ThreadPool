add_executable(
        ThreadPoolExample
        main.cpp
)

target_link_libraries(
        ThreadPoolExample
        PRIVATE
            ThreadPool
)