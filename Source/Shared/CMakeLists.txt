# Tales of Priston - Shared Module
# Shared ECS components, protocol definitions, config schemas

file(GLOB_RECURSE B3D_SHARED_SOURCE_FILES
	"*.cpp"
	"*.h"
)

add_library(TalesOfPristonShared STATIC ${B3D_SHARED_SOURCE_FILES})
target_include_directories(TalesOfPristonShared PUBLIC .)
target_link_libraries(TalesOfPristonShared TucanoEngine)
