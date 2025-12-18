cmake_minimum_required(VERSION 3.10)
project(npc_game)

set(CMAKE_CXX_STANDARD 17)

# Основные исходные файлы
add_executable(npc_game 
    main.cpp
    npc.cpp
    dragon.cpp
    elf.cpp
    druid.cpp
)

# Подключение потоков
find_package(Threads REQUIRED)
target_link_libraries(npc_game Threads::Threads)

# Проверяем, есть ли тестовый файл
set(TEST_FILE tests/tests.cpp)
if(EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/${TEST_FILE})
    message(STATUS "Found test file: ${TEST_FILE}")
    
    enable_testing()
    
    # Попробуем найти GTest
    find_package(GTest QUIET)
    
    if(GTest_FOUND)
        message(STATUS "Found GTest: ${GTEST_LIBRARIES}")
        
        # Создаем тестовый исполняемый файл
        add_executable(npc_tests 
            tests/tests.cpp
            npc.cpp
            dragon.cpp
            elf.cpp
            druid.cpp
        )
        
        target_link_libraries(npc_tests 
            GTest::gtest 
            GTest::gtest_main 
            Threads::Threads
        )
        
        add_test(NAME npc_tests COMMAND npc_tests)
    else()
        # Попробуем использовать локальный googletest
        message(STATUS "GTest not found, checking for local googletest...")
        if(EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/googletest/CMakeLists.txt)
            message(STATUS "Using local googletest")
            
            # Добавляем googletest как поддиректорию
            add_subdirectory(googletest)
            
            add_executable(npc_tests 
                tests/tests.cpp
                npc.cpp
                dragon.cpp
                elf.cpp
                druid.cpp
            )
            
            target_link_libraries(npc_tests 
                gtest
                gtest_main
                Threads::Threads
            )
            
            add_test(NAME npc_tests COMMAND npc_tests)
        else()
            message(WARNING "GTest not found and no local googletest, skipping tests")
        endif()
    endif()
else()
    message(WARNING "Test file not found: ${TEST_FILE}")
endif()