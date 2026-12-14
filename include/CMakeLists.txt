add_library(ds INTERFACE
        TForwardList.h
        TList.h
        TMinStack.h
        TQueue.h
        TStack.h
        TVector.h)
target_include_directories(ds INTERFACE ${CMAKE_CURRENT_SOURCE_DIR})