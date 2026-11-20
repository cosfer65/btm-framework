function (collect_frm_sources SRC_FILES)

    set (LOCAL_FILES)
    # colect source files in src directory and its subdirectories
    file(GLOB LOCAL_FILES CONFIGURE_DEPENDS
        "${CMAKE_CURRENT_SOURCE_DIR}/src/*.c"
        "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
        "${CMAKE_CURRENT_SOURCE_DIR}/src/*.h"
        "${CMAKE_CURRENT_SOURCE_DIR}/src/*.hpp"
    )

    file(GLOB SUBDIRS
        LIST_DIRECTORIES true
        "${CMAKE_CURRENT_SOURCE_DIR}/src/*"
    )

    foreach(subdir ${SUBDIRS})
        if (IS_DIRECTORY ${subdir})
            message (STATUS "Collecting source files from subdirectory: ${subdir}")
            file(GLOB SUBDIR_FILES CONFIGURE_DEPENDS
                "${subdir}/*.c"
                "${subdir}/*.cpp"
                "${subdir}/*.h"
                "${subdir}/*.hpp"
            )
            list(APPEND LOCAL_FILES ${SUBDIR_FILES})
            get_filename_component(dir_name ${subdir} NAME)
            source_group("Source Files/${dir_name}" FILES ${SUBDIR_FILES})
        endif()
    endforeach()

    # colect header files in include directory and its subdirectories
    file(GLOB LOCAL_HEADERS CONFIGURE_DEPENDS
        "${CMAKE_CURRENT_SOURCE_DIR}/include/*.h"
        "${CMAKE_CURRENT_SOURCE_DIR}/include/*.hpp"
    )
    list(APPEND LOCAL_FILES ${LOCAL_HEADERS})

    file(GLOB SUBDIRS
        LIST_DIRECTORIES true
        "${CMAKE_CURRENT_SOURCE_DIR}/include/*"
    )

    foreach(subdir ${SUBDIRS})
        if (IS_DIRECTORY ${subdir})
            message (STATUS "Collecting header files from subdirectory: ${subdir}")
            file(GLOB SUBDIR_FILES CONFIGURE_DEPENDS
                "${subdir}/*.h"
                "${subdir}/*.hpp"
            )
            list(APPEND LOCAL_FILES ${SUBDIR_FILES})
            get_filename_component(dir_name ${subdir} NAME)
            source_group("Header Files/${dir_name}" FILES ${SUBDIR_FILES})
        endif()
    endforeach()

    # message (STATUS "Collected framework source files:")
    # foreach(tutorial ${LOCAL_FILES})
    #     message (STATUS "Found source file: ${tutorial}")
    # endforeach()

    set(${SRC_FILES} "${LOCAL_FILES}" PARENT_SCOPE) # Pass value back
endfunction()