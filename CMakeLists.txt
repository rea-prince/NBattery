cmake_minimum_required(VERSION 3.10)

set(PROJECT_NAME "NBattery")
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

project(
	${PROJECT_NAME}
	VERSION 1.0
	LANGUAGES C RC
)

file(
	GLOB
	SRC_FILES
	"${PROJECT_SOURCE_DIR}/src/*.c"
	"${PROJECT_SOURCE_DIR}/res/*.rc"
)

add_executable(${PROJECT_NAME} WIN32 ${SRC_FILES})

target_include_directories(
	${PROJECT_NAME}
	PRIVATE
	"${PROJECT_SOURCE_DIR}/include"
)
target_link_libraries(${PROJECT_NAME} PRIVATE
	user32
	gdi32
	kernel32
	advapi32
)
