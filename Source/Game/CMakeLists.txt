# Tales of Priston - Game Module
# Game-specific gameplay code, systems, components

file(GLOB_RECURSE B3D_GAME_SOURCE_FILES
	"*.cpp"
	"*.h"
)

add_library(TalesOfPristonGame STATIC ${B3D_GAME_SOURCE_FILES})
target_include_directories(TalesOfPristonGame PUBLIC .)
target_link_libraries(TalesOfPristonGame TucanoEngine TalesOfPristonShared)
