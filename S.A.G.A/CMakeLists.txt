cmake_minimum_required(VERSION 3.20)
project(SAGA VERSION 1.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(include)

set(SOURCES
    src/SagaCore.cpp
    src/AudioInterface.cpp
    src/SpeechEngine.cpp
    src/CommandProcessor.cpp
    src/MemoryManager.cpp
    src/ScheduleManager.cpp
    src/sqlite3.c
    main.cpp
)
set_source_files_properties(src/sqlite3.c PROPERTIES LANGUAGE C)

add_executable(saga ${SOURCES})

if(WIN32)
    target_link_libraries(saga winmm sapi ole32)
endif()