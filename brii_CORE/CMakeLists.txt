cmake_minimum_required (VERSION 3.21)

project(brii_CORE CXX)

set(PUBLIC_CORE
 Public/MemoryManager.h
)

set(PRIVATE_CORE
 Private/MemoryManager.cpp
)

set(CORE_SERVICES
Core_Services/CoreServices.h
)

set(SETTINGS_ENGINE
 Settings/Settings_BriiEngine.h
 Settings/Settings_FileSystem.h
 Settings/Settings_LogEngine.h
 Settings/Settings_UiEngine.h
 Settings/Settings_WindowEngine.h
 Settings/Settings_locString.h
 Settings/Settings_JobSystem.h
 Settings/Settings_Thread.h
 Settings/Settings_Time.h
)

set(DATA_MANAGER
dataManager/algorithms_brii.h
dataManager/algorithms_brii.cpp
dataManager/containerTypes_manager.h
dataManager/containerTypes_manager.cpp
dataManager/convertion_DataManager.h
dataManager/convertion_DataManager.cpp
dataManager/dataTypes_brii.h
dataManager/dataTypes_brii.cpp

dataManager/Public/portability_variables.h
dataManager/Private/portability_variables.cpp

dataManager/uniquePtr/uniquePtrT_brii.h 
dataManager/uniquePtr/uniquePtrT_brii.cpp

dataManager/vector_brii/vectorT_brii.h
)

set(FILES_CORE_MANAGER
files_CoreManager/files_Core.cpp
files_CoreManager/files_Core.h
)

set(SYSTEM_MANAGER
systemManager/logger.h          #////===MULTIPLATFORM LIBRARY====
systemManager/logger.cpp
systemManager/platform_Manager.h
)

set(THREAD_CORE
threadCore/thread_Manager.h
threadCore/thread_Manager.cpp
)

set(BINARIES_FORMATS
material_binFormat.h
mesh_binFormat.h
model_binFormat.h
texturesPack_binFormat.h
)

set(STRING_ID_CORE 
String/stringID_brii.h
String/stringID_brii.cpp
String/BriiType_string.h
String/BriiType_string.cpp
)

set(LOCALIZATION_CORE
Localization/LocalizationString_brii.h
Localization/LocalizationString_brii.cpp
Localization/Public/SourceLocation_brii.h
Localization/Private/SourceLocation_brii.cpp
Localization/Public/LocStr_Calls.h
Localization/Private/LocStr_Calls.cpp
)

set(DIRECTORIES_AND_FILES
 Directories_and_Files/Public/DirAndFile_Manager.h
 Directories_and_Files/Public/DirAndFiles_info.h
 Directories_and_Files/Public/FilesAssets_brii.h
)

#add_executable(briiCore
#${APLICATION_ENGINE}
#${SETTINGS_ENGINE}
#${DATA_MANAGER}
#${FILES_CORE_MANAGER}
#${SYSTEM_MANAGER}
#${THREAD_CORE}
#${0BINARIES_FORMATS}
#glm_lib.h
#libs_in_CORE.h
#main_core.h
#main_core.cpp
#)

add_library(brii_CORE STATIC
 ${APLICATION_ENGINE}
 ${CORE_SERVICES}  #New added 08/12/2026
 ${SETTINGS_ENGINE}
 ${DATA_MANAGER}
 ${FILES_CORE_MANAGER}
 ${SYSTEM_MANAGER}
 ${THREAD_CORE}
 ${BINARIES_FORMATS}
 ${STRING_ID_CORE}  #New added 08/12/2026
 ${LOCALIZATION_CORE}  #New added 08/12/2026
 ${DIRECTORIES_AND_FILES}  #New added 08/12/2026
 ${PUBLIC_CORE} #New added 12/12/2026
 ${PRIVATE_CORE} #New added 12/12/2026
 glm_lib.h
 libs_in_CORE.h
 main_core.h
 main_core.cpp
)


if(TARGET_PLATFORM STREQUAL "PC")

 ##set(APPLICATION_PC
 ## Application_Engine/Private/Application_PC.cpp
 ##)

target_sources(brii_CORE PRIVATE ${APPLICATION_PC})
target_link_libraries(brii_CORE PRIVATE SDL3::SDL3-shared)
target_include_directories(brii_CORE PRIVATE ${APPLICATION_PC})

endif()

#target_link_libraries(briiCore PUBLIC
#assimp::assimp
#glm::glm
#ktx
#)


target_link_libraries(brii_CORE PRIVATE
assimp::assimp
glm::glm
ktx
thirdParty_Libs
Brii_Platform
Brii_GraphicsInterface
)

target_include_directories(brii_CORE PUBLIC ${glm_SOURCE_DIR})

target_include_directories(brii_CORE PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_include_directories(brii_CORE PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/brii_CORE")

target_include_directories(brii_CORE PRIVATE
 ${APLICATION_ENGINE}
 ${CORE_SERVICES} #New added 08/12/2026
 ${SETTINGS_ENGINE}
 ${DATA_MANAGER}
 ${FILES_CORE_MANAGER}
 ${SYSTEM_MANAGER}
 ${THREAD_CORE}
 ${BINARIES_FORMATS}
 ${STRING_ID_CORE}
 ${LOCALIZATION_CORE}
 ${DIRECTORIES_AND_FILES}
 glm_lib.h
 libs_in_CORE.h
 main_core.h
 main_core.cpp
)

if(UNIX AND NOT APPLE)
    target_link_libraries(brii_CORE PRIVATE
            m
            pthread
            dl
    )


    target_compile_options(brii_CORE PRIVATE
            -Wall
            -Wextra
            -Werror
    )


endif()


if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    add_compile_options(-Wno-error)
    target_compile_options(brii_CORE PRIVATE -Wno-error)
endif()



#target_include_directories(briiCore PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/brii_CORE")
#target_include_directories(briiCore PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
