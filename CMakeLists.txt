cmake_minimum_required(VERSION 3.21)
project(GameOfLife)

include("${CMAKE_CURRENT_LIST_DIR}/tooling/findBitloop.cmake")

bitloop_enable_languages(LANGUAGES C CXX)

# ---------------------------------  flags  ----------------------------------

# if this Cmake project open as root, BITLOOP_DEV_MODE overrides child projects
# set(BITLOOP_DEV_MODE TRUE)

# ------------------  configure project hierarchy/sources  -------------------

set(SRC_DIR "${CMAKE_CURRENT_LIST_DIR}/GameOfLife")
file(GLOB_RECURSE SIM_SOURCES CONFIGURE_DEPENDS
	"${SRC_DIR}/*.cpp"
	"${SRC_DIR}/*.h"
	"${SRC_DIR}/*.hpp"
)

# Create new project
bitloop_new_project(GameOfLife ${SIM_SOURCES})

# Add dependency projects
#bitloop_add_dependency(GameOfLife  "./path/to/project")

 # finalize (project discovery pass stops here)
bitloop_finalize()

# ---------  configure your target (compile options, packages, etc)  ---------

# fast math
#if (NOT CMAKE_SYSTEM_NAME STREQUAL "Emscripten")
#	if (MSVC)
#		target_compile_options(GameOfLife PRIVATE /arch:AVX2 /fp:fast)
#	else() # GCC/Clang
#		target_compile_options(GameOfLife PRIVATE -mavx2 -mfma -ffp-contract=fast -ffast-math -fno-math-errno)
#	endif()
#else()
#	target_compile_options(GameOfLife PRIVATE -O3 -flto -msimd128 -mrelaxed-simd -ffast-math -ffp-contract=fast -fno-math-errno)
#endif()

