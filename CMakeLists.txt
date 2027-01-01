# Name:        CMakeLists.txt
# Description: build of The Simpsons: the game (from its assets, in a window or headless) and its development tools
# Version:     0.1.0
# Created:     05-11-2026
# Modified:    13-11-2026
# Author:      Sebastian Toyos
cmake_minimum_required(VERSION 3.20)
project(simpsons VERSION 2.0.0 LANGUAGES C CXX)    # (the port's release: The Simpsons' OPTIONS shows it)

# A generator of one configuration (Makefiles, Ninja: Linux's and macOS's by default) given no build type builds the
# game optimized, as the packages are (outrunners-port's: without, it is slower)
get_property(SIMPSONS_MULTI_CONFIG GLOBAL PROPERTY GENERATOR_IS_MULTI_CONFIG)
if(NOT SIMPSONS_MULTI_CONFIG AND NOT CMAKE_BUILD_TYPE)
	set(CMAKE_BUILD_TYPE Release CACHE STRING "The build type: Release unless given" FORCE)
endif()

# The testing builds' suffix to the version The Simpsons' OPTIONS shows (-TEST and the CI run's number), from the
# environment's SIMPSONS_VERSION_SUFFIX unless given
set(SIMPSONS_VERSION_SUFFIX "$ENV{SIMPSONS_VERSION_SUFFIX}" CACHE STRING "The suffix of the version OPTIONS shows")

# The packages a player downloads carry SDL2 inside the games, built from its own source (tmnt-port's): the package is
# the executables alone, no library beside them. Its source: SIMPSONS_SDL2_SOURCE where this computer has one (a
# copy of SDL's release-2.32.10, build/downloads/SDL2-src), else SDL's repository at that tag
option(SIMPSONS_STATIC_SDL2 "Build SDL2 from its source into the executables" OFF)
set(SIMPSONS_SDL2_SOURCE ${CMAKE_SOURCE_DIR}/build/downloads/SDL2-src CACHE PATH "SDL2's source (release-2.32.10)")

# The devices (ports/PLAN.md, D), as tmnt-port's: the Nintendo Switch with devkitPro's toolchain
# (aarch64-none-elf-cmake: ports/switch/switch.cmake), Anbernic's H700 handhelds on their stock firmware with the
# toolchain ports/anbernic/zig_aarch64.cmake (ports/anbernic/anbernic.cmake), Android with the NDK's toolchain
# (ports/android/android.cmake). A device builds the two games alone (its own targets: simpsons_switch_games,
# simpsons_anbernic_games, simpsons_apks), from the assets pack a maker put in or the one it makes from the player's
# ROM set on the device; no window of the first run, no makers
if(NINTENDO_SWITCH OR CMAKE_SYSTEM_NAME STREQUAL "NintendoSwitch")
	set(SIMPSONS_SWITCH ON)
	set(SIMPSONS_DEVICE ON)
elseif(ANDROID)
	set(SIMPSONS_ANDROID ON)
	set(SIMPSONS_DEVICE ON)
endif()
option(SIMPSONS_ANBERNIC "Build for Anbernic's H700 handhelds (ports/anbernic/anbernic.cmake)" OFF)
if(SIMPSONS_ANBERNIC)
	set(SIMPSONS_DEVICE ON)
endif()
# iOS and iPadOS: Xcode's toolchain through CMake's Xcode generator (CMAKE_SYSTEM_NAME iOS: ports/ios/ios.cmake, its
# target simpsons_ios_games)
if(CMAKE_SYSTEM_NAME STREQUAL "iOS")
	set(SIMPSONS_IOS ON)
	set(SIMPSONS_DEVICE ON)
endif()

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Every executable lands in build/bin (SIMPSONS_BIN_DIR), whatever the generator or configuration
set(SIMPSONS_BIN_DIR ${CMAKE_SOURCE_DIR}/build/bin CACHE PATH "Where the executables go")
foreach(config IN ITEMS "" _DEBUG _RELEASE _RELWITHDEBINFO _MINSIZEREL)
	set(CMAKE_RUNTIME_OUTPUT_DIRECTORY${config} ${SIMPSONS_BIN_DIR})
endforeach()

if(MSVC)
	add_compile_options(/W3 /utf-8)
	add_compile_definitions(_CRT_SECURE_NO_WARNINGS)
	# with SIMPSONS_STATIC_SDL2 the C runtime goes inside the executables too: they need no Visual C++
	# redistributable on the player's machine
	if(SIMPSONS_STATIC_SDL2)
		set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
		set(CMAKE_POLICY_DEFAULT_CMP0091 NEW)    # (SDL2's targets too)
	endif()
endif()

# The sets of warnings that the decompiled C does not go by
if(MSVC)
	set(SIMPSONS_GAME_OPTIONS /bigobj /wd4244 /wd4146 /wd4102 /wd4305)
else()
	set(SIMPSONS_GAME_OPTIONS -fno-strict-aliasing)
endif()

# A strict build, for the plays (tools/check_plays.py): it stops where the C follows a NULL, reads past the end of a
# table, reads a number at an address that is not for its size, divides by 0, shifts too far or overflows a signed
# number. GCC and Clang
option(SIMPSONS_STRICT "Stop at what C does not define" OFF)
if(SIMPSONS_STRICT)
	add_compile_options(-fsanitize=alignment,bounds,null,shift,integer-divide-by-zero,signed-integer-overflow,bool
		-fsanitize-trap=all -fno-sanitize-recover=all)
endif()

find_package(Python3 COMPONENTS Interpreter)

# zlib's inflate (the ROM set's .zip, the assets' PNG files)
add_library(simpsons_inflate STATIC runtime/src/inflate.c)
target_include_directories(simpsons_inflate PUBLIC runtime/src)

# The game's tiles and sprites' cells, by their numbers (runtime/src/pictures.c, game/pictures.h)
add_library(simpsons_pictures STATIC runtime/src/pictures.c)
target_include_directories(simpsons_pictures PUBLIC runtime/include)

# The game's assets (game/assets.h), each file as it is, and its settings and high scores (settings.c, game/settings.h)
add_library(simpsons_assets STATIC runtime/src/assets.c runtime/src/assets_pack.c runtime/src/rom_set.c
	runtime/src/rom_data.c runtime/src/rom_pictures.c runtime/src/layout_simpsons.c
	runtime/src/layout_simpsons2pj.c runtime/src/asset_text.c runtime/src/data_lists.c
	runtime/src/settings.c runtime/src/png.c)
target_include_directories(simpsons_assets PUBLIC runtime/include)
target_link_libraries(simpsons_assets PUBLIC simpsons_pictures simpsons_inflate)

# The save states' file (runtime/src/state.c, simpsons/state.h); what the game puts in it is runtime/src/game_state.c's
add_library(simpsons_state STATIC runtime/src/state.c)
target_include_directories(simpsons_state PUBLIC runtime/include)

# The game's screen (runtime/src/screen.c, game/screen.h, docs/screen.md): its three layers of tiles, its sprites and its
# colours into a picture; and the ports' drawing of it, the same picture made for slow computers and with WIDE
# (runtime/src/view.c, game/view.h)
add_library(simpsons_screen STATIC runtime/src/screen.c runtime/src/view.c)
target_link_libraries(simpsons_screen PUBLIC simpsons_pictures simpsons_state)

# The plays' scripts (simpsons/script.h)
add_library(simpsons_script STATIC runtime/src/script.c)
target_include_directories(simpsons_script PUBLIC runtime/include)

# The game's sound (game/native_sound.h, docs/native_sound.md): its songs and its effects (src/sound) over a synthesizer of
# four operators and a sampler, in integers
file(GLOB SIMPSONS_SOUND_PROGRAM CONFIGURE_DEPENDS ${CMAKE_SOURCE_DIR}/src/sound/*.c)
add_library(simpsons_native_sound STATIC runtime/src/native_sound.c runtime/src/sound_program.c
	runtime/src/music.c runtime/src/rom_sound.c runtime/src/sound_synth.c runtime/src/sound_sampler.c runtime/src/game_sound.c
	${SIMPSONS_SOUND_PROGRAM})
target_include_directories(simpsons_native_sound PUBLIC runtime/include runtime/src PRIVATE src/sound)
target_link_libraries(simpsons_native_sound PUBLIC simpsons_assets simpsons_state)
target_compile_options(simpsons_native_sound PRIVATE ${SIMPSONS_GAME_OPTIONS})

# What the sound tells its voices in each song and each effect (tools/check_sounds.py): the sound's C once more, its calls of
# the layer under another name (heard_...), which tools/sound_calls.c writes down and makes
add_executable(simpsons_sound_calls EXCLUDE_FROM_ALL tools/sound_calls.c)
add_library(simpsons_heard_sound OBJECT EXCLUDE_FROM_ALL ${SIMPSONS_SOUND_PROGRAM})
target_include_directories(simpsons_heard_sound PRIVATE runtime/include)
foreach(call IN ITEMS synth_instrument synth_level synth_pitch synth_key_on synth_key_off synth_fast_release synth_connection
		synth_lfo_frequency synth_lfo_waveform synth_vibrato_depth synth_tremolo_depth synth_lfo_sensitivity sampler_reset
		sample_choose sample_volume sample_pitch sample_pan sample_start sample_stop)
	target_compile_definitions(simpsons_heard_sound PRIVATE ${call}=heard_${call})
endforeach()
target_include_directories(simpsons_sound_calls PRIVATE src/sound)
target_link_libraries(simpsons_sound_calls PRIVATE simpsons_heard_sound simpsons_native_sound)

# The game: its program (src/) on its runtime: its screen, its controls (cabinet.c), its frames (game_program.c), its data by
# name, from the assets (program_data.c), the rules it is played by (rules.c), and game.c, what the ports run (game/game.h).
# simpsons_game_headless runs it with no screen or sound, for the plays of tests/ (tools/check_plays.py)
file(GLOB_RECURSE SIMPSONS_DECOMPILED CONFIGURE_DEPENDS ${CMAKE_SOURCE_DIR}/src/*.c)
list(FILTER SIMPSONS_DECOMPILED EXCLUDE REGEX "/sound/[^/]*\\.c$")    # (the sound's: simpsons_native_sound)
set(SIMPSONS_GAME_SOURCES runtime/src/game.c runtime/src/game_program.c runtime/src/cabinet.c runtime/src/program_data.c
	runtime/src/play_record.c runtime/src/rules.c runtime/src/game_state.c ${SIMPSONS_DECOMPILED})
add_library(simpsons_game_decompiled STATIC ${SIMPSONS_GAME_SOURCES})
target_include_directories(simpsons_game_decompiled PUBLIC runtime/include PRIVATE runtime/src src src/sound)
target_link_libraries(simpsons_game_decompiled PUBLIC simpsons_screen simpsons_native_sound simpsons_assets simpsons_script)
target_compile_options(simpsons_game_decompiled PRIVATE ${SIMPSONS_GAME_OPTIONS})
set(SIMPSONS_WINDOW_PROGRAM simpsons_game_decompiled)
if(NOT SIMPSONS_DEVICE)
	add_executable(simpsons_game_headless ports/headless/main.c ports/headless/port_options.c)
	target_link_libraries(simpsons_game_headless PRIVATE simpsons_game_decompiled)
	# simpsons_assets_check: what the game makes from the player's ROM set against the assets folder (ports/headless/assets_check.c)
	add_executable(simpsons_assets_check ports/headless/assets_check.c)
	target_include_directories(simpsons_assets_check PRIVATE runtime/src src/sound)
	target_link_libraries(simpsons_assets_check PRIVATE simpsons_game_decompiled)
endif()

# The console version (The Simpsons Mr. Plow Edition, console/PLAN.md): the same game with the console's own versions of the
# functions console/replaced.txt lists (console/*.c, SIMPSONS_CONSOLE: their originals are the decompiled C's
# CONSOLE_ORIGINAL definitions, original_name there), its menus written with the game's own letters. Its OPTIONS show
# the version (SIMPSONS_VERSION: the project's, and SIMPSONS_VERSION_SUFFIX)
file(GLOB SIMPSONS_CONSOLE_SOURCES CONFIGURE_DEPENDS ${CMAKE_SOURCE_DIR}/console/*.c)
add_library(simpsons_console_game STATIC ${SIMPSONS_GAME_SOURCES} ${SIMPSONS_CONSOLE_SOURCES})
target_include_directories(simpsons_console_game PUBLIC runtime/include console PRIVATE runtime/src src src/sound)
target_compile_definitions(simpsons_console_game PUBLIC SIMPSONS_CONSOLE
	SIMPSONS_VERSION="${PROJECT_VERSION}${SIMPSONS_VERSION_SUFFIX}")
target_link_libraries(simpsons_console_game PUBLIC simpsons_screen simpsons_native_sound simpsons_assets simpsons_script)
target_compile_options(simpsons_console_game PRIVATE ${SIMPSONS_GAME_OPTIONS})
# simpsons_console_headless: The Simpsons Mr. Plow Edition with no window, for quick checks (ports/headless/port_options.c: its
# menus' actions, WIDE, its frames as pictures, and it ends at --frames), its letters' font.bmp beside it
if(NOT SIMPSONS_DEVICE)
	add_executable(simpsons_console_headless ports/headless/main.c ports/headless/port_options.c)
	target_link_libraries(simpsons_console_headless PRIVATE simpsons_console_game)
	add_custom_command(TARGET simpsons_console_headless POST_BUILD
		COMMAND ${CMAKE_COMMAND} -E copy_if_different ${CMAKE_SOURCE_DIR}/ports/sdl2/font/font.bmp
			${CMAKE_SOURCE_DIR}/console/art/chevimanports.bmp $<TARGET_FILE_DIR:simpsons_console_headless>)
endif()
# MULTIPLAYER, the LAN game (console/PLAN.md, 11): arcade-lan, a repository of its own (lan/, or ARCADE_LAN_DIR
# where it is), as tmnt-port's; without it the LAN page says NO NETWORK. iOS refuses broadcasts to an app without
# Apple's multicast entitlement: the rooms there found by the library's SEEKs and sweeps (ARCADE_LAN_NO_BROADCAST)
set(ARCADE_LAN_DIR ${CMAKE_SOURCE_DIR}/lan CACHE PATH "arcade-lan's sources, for The Simpsons' LAN game")
if(EXISTS ${ARCADE_LAN_DIR}/CMakeLists.txt)
	if(CMAKE_SYSTEM_NAME STREQUAL "iOS")
		set(ARCADE_LAN_NO_BROADCAST ON CACHE BOOL "" FORCE)
	endif()
	add_subdirectory(${ARCADE_LAN_DIR} ${CMAKE_BINARY_DIR}/arcade_lan)
	target_link_libraries(simpsons_console_game PUBLIC arcade_lan)
	target_compile_definitions(simpsons_console_game PUBLIC SIMPSONS_LAN)
endif()

# SDL_GameControllerDB (ports/sdl2/controllerdb, zlib License): the community's mappings of game controllers, this
# platform's lines built into the window port's games (a player's report on tmnt-port: an Nvidia Shield's PS4 and Xbox
# controllers). SIMPSONS_CONTROLLER_DB to whatever links it: main.c gives SDL the mappings as it starts. The Switch and
# the Anbernic keep their own controls
if(SIMPSONS_WINDOW_PROGRAM AND NOT SIMPSONS_SWITCH AND NOT SIMPSONS_ANBERNIC)
	if(ANDROID)
		set(SIMPSONS_CONTROLLER_PLATFORM "Android")
	elseif(CMAKE_SYSTEM_NAME STREQUAL "iOS")
		set(SIMPSONS_CONTROLLER_PLATFORM "iOS")
	elseif(APPLE)
		set(SIMPSONS_CONTROLLER_PLATFORM "Mac OS X")
	elseif(WIN32)
		set(SIMPSONS_CONTROLLER_PLATFORM "Windows")
	else()
		set(SIMPSONS_CONTROLLER_PLATFORM "Linux")
	endif()
	set(SIMPSONS_CONTROLLER_DB_C ${CMAKE_BINARY_DIR}/controller_db.c)
	add_custom_command(OUTPUT ${SIMPSONS_CONTROLLER_DB_C}
		COMMAND ${CMAKE_COMMAND} -DDB=${CMAKE_SOURCE_DIR}/ports/sdl2/controllerdb/gamecontrollerdb.txt
			"-DPLATFORM=${SIMPSONS_CONTROLLER_PLATFORM}" -DOUT=${SIMPSONS_CONTROLLER_DB_C}
			-P ${CMAKE_SOURCE_DIR}/ports/sdl2/controllerdb/embed.cmake
		DEPENDS ${CMAKE_SOURCE_DIR}/ports/sdl2/controllerdb/gamecontrollerdb.txt
			${CMAKE_SOURCE_DIR}/ports/sdl2/controllerdb/embed.cmake
		COMMENT "SDL_GameControllerDB's mappings for ${SIMPSONS_CONTROLLER_PLATFORM}"
		VERBATIM)
	add_library(simpsons_controller_db STATIC ${SIMPSONS_CONTROLLER_DB_C})
	set_target_properties(simpsons_controller_db PROPERTIES POSITION_INDEPENDENT_CODE ON)
	target_compile_definitions(simpsons_controller_db INTERFACE SIMPSONS_CONTROLLER_DB)
endif()

# CONTROLS' pictures (ports/sdl2/prompts: Kenney's Input Prompts Pixel, CC0) built into the games that have no file
# beside them: the Switch's, an .nro or an .nsp's executable alone. SIMPSONS_PROMPTS_EMBEDDED to whatever links it:
# main.c reads the sheet from there. And two checks on a computer, never a player's build: SIMPSONS_PAD_CHECK, the
# games with --pads (SDL's virtual game controllers, and --actions' "pad": CONTROLS binds a controller's buttons with
# none plugged in), and SIMPSONS_SWITCH_CHECK, The Simpsons Mr. Plow Edition as the Switch has it (its menus, WIDE
# 16:9, CONTROLS with the Switch's buttons' pictures out of the executable), with --pads
option(SIMPSONS_PAD_CHECK "Build the games with --pads, SDL's virtual game controllers, to check CONTROLS" OFF)
option(SIMPSONS_SWITCH_CHECK "Build The Simpsons Mr. Plow Edition as the Switch's, to check it on a computer" OFF)
if(SIMPSONS_WINDOW_PROGRAM AND (SIMPSONS_SWITCH OR SIMPSONS_SWITCH_CHECK))
	set(SIMPSONS_PROMPTS_C ${CMAKE_BINARY_DIR}/prompts_sheet.c)
	add_custom_command(OUTPUT ${SIMPSONS_PROMPTS_C}
		COMMAND ${CMAKE_COMMAND} -DSHEET=${CMAKE_SOURCE_DIR}/ports/sdl2/prompts/input_prompts.bmp
			-DOUT=${SIMPSONS_PROMPTS_C} -P ${CMAKE_SOURCE_DIR}/ports/sdl2/prompts/embed.cmake
		DEPENDS ${CMAKE_SOURCE_DIR}/ports/sdl2/prompts/input_prompts.bmp
			${CMAKE_SOURCE_DIR}/ports/sdl2/prompts/embed.cmake
		COMMENT "CONTROLS' pictures into the executable"
		VERBATIM)
	add_library(simpsons_prompts STATIC ${SIMPSONS_PROMPTS_C})
	set_target_properties(simpsons_prompts PROPERTIES POSITION_INDEPENDENT_CODE ON)
	target_compile_definitions(simpsons_prompts INTERFACE SIMPSONS_PROMPTS_EMBEDDED)
	# (and the console's splash, console/art/chevimanports.bmp, with them: SIMPSONS_SPLASH_EMBEDDED)
	set(SIMPSONS_SPLASH_C ${CMAKE_BINARY_DIR}/splash_picture.c)
	add_custom_command(OUTPUT ${SIMPSONS_SPLASH_C}
		COMMAND ${CMAKE_COMMAND} -DPICTURE=${CMAKE_SOURCE_DIR}/console/art/chevimanports.bmp
			-DOUT=${SIMPSONS_SPLASH_C} -P ${CMAKE_SOURCE_DIR}/console/art/embed.cmake
		DEPENDS ${CMAKE_SOURCE_DIR}/console/art/chevimanports.bmp ${CMAKE_SOURCE_DIR}/console/art/embed.cmake
		COMMENT "The splash into the executable"
		VERBATIM)
	add_library(simpsons_splash STATIC ${SIMPSONS_SPLASH_C})
	set_target_properties(simpsons_splash PROPERTIES POSITION_INDEPENDENT_CODE ON)
	target_compile_definitions(simpsons_splash INTERFACE SIMPSONS_SPLASH_EMBEDDED)
endif()

# The games in a window (ports/sdl2): The Simpsons Arcade Game, the decompiled program where src/ has it
# (SIMPSONS_WINDOW_PROGRAM), else the translation scaffold; and The Simpsons, the console version. SDL2 from the
# system, or on Windows the development package unpacked in build/downloads/sdl2, its library beside the executables;
# or, with SIMPSONS_STATIC_SDL2, SDL2 built from its own source into them. On a device, the device's own build
if(SIMPSONS_WINDOW_PROGRAM AND SIMPSONS_SWITCH)
	include(ports/switch/switch.cmake)
elseif(SIMPSONS_WINDOW_PROGRAM AND SIMPSONS_ANBERNIC)
	include(ports/anbernic/anbernic.cmake)
elseif(SIMPSONS_WINDOW_PROGRAM AND SIMPSONS_ANDROID)
	include(ports/android/android.cmake)
elseif(SIMPSONS_WINDOW_PROGRAM AND SIMPSONS_IOS)
	include(ports/ios/ios.cmake)
endif()
if(SIMPSONS_WINDOW_PROGRAM AND NOT SIMPSONS_DEVICE)
	if(SIMPSONS_STATIC_SDL2)
		include(FetchContent)
		if(EXISTS ${SIMPSONS_SDL2_SOURCE}/CMakeLists.txt)
			set(FETCHCONTENT_SOURCE_DIR_SDL2 ${SIMPSONS_SDL2_SOURCE})
		endif()
		FetchContent_Declare(SDL2 GIT_REPOSITORY https://github.com/libsdl-org/SDL.git GIT_TAG release-2.32.10
			GIT_SHALLOW TRUE)
		set(SDL_SHARED OFF CACHE BOOL "" FORCE)
		set(SDL_STATIC ON CACHE BOOL "" FORCE)
		set(SDL_TEST OFF CACHE BOOL "" FORCE)
		set(SDL_FORCE_STATIC_VCRT ON CACHE BOOL "" FORCE)    # (MSVC: the C runtime inside, as the game's)
		set(SDL_CCACHE OFF CACHE BOOL "" FORCE)
		FetchContent_MakeAvailable(SDL2)
		set(SIMPSONS_SDL2 SDL2::SDL2-static)
		set(SIMPSONS_SDL2_LICENSE ${sdl2_SOURCE_DIR}/LICENSE.txt)
		set(SDL2_FOUND TRUE)
	else()
		set(SIMPSONS_SDL2_UNPACKED "")
		if(WIN32)
			file(GLOB SIMPSONS_SDL2_UNPACKED ${CMAKE_SOURCE_DIR}/build/downloads/sdl2/SDL2-*/cmake)
		endif()
		find_package(SDL2 CONFIG QUIET HINTS ${SIMPSONS_SDL2_UNPACKED})
		set(SIMPSONS_SDL2 SDL2::SDL2)
		file(GLOB SIMPSONS_SDL2_LICENSE ${CMAKE_SOURCE_DIR}/build/downloads/sdl2/SDL2-*/LICENSE.txt)
	endif()
	if(SDL2_FOUND)
		if(TARGET SDL2::SDL2main)
			list(APPEND SIMPSONS_SDL2 SDL2::SDL2main)
		endif()

		# the executables' icon on Windows, which SDL gives the windows too: the project's (ports/sdl2/icon/simpsons.ico,
		# Homer at the window, the picture Sebas chose for the computers and the devices, made of simpsons.png by
		# make_ico.py), or a picture of the player's own where this computer has one (SIMPSONS_PC_ICON, else
		# local/icon_pc.png: local/ holds the player's own pictures, never committed), made an .ico here
		# (ports/sdl2/icon/make_ico.py, Pillow's)
		set(SIMPSONS_PC_ICON "" CACHE FILEPATH "The executables' icon on Windows: a picture of the player's own")
		set(SIMPSONS_PC_PICTURE ${SIMPSONS_PC_ICON})
		if(NOT SIMPSONS_PC_PICTURE AND EXISTS ${CMAKE_SOURCE_DIR}/local/icon_pc.png)
			set(SIMPSONS_PC_PICTURE ${CMAKE_SOURCE_DIR}/local/icon_pc.png)
		endif()
		set(SIMPSONS_ICON_RC "")
		if(WIN32 AND SIMPSONS_PC_PICTURE AND Python3_FOUND)
			# (made as CMake configures: again when the picture changes)
			set(SIMPSONS_OWN_ICON ${CMAKE_BINARY_DIR}/icon)
			execute_process(COMMAND ${Python3_EXECUTABLE} ${CMAKE_SOURCE_DIR}/ports/sdl2/icon/make_ico.py
				${SIMPSONS_PC_PICTURE} ${SIMPSONS_OWN_ICON}/own_icon.ico RESULT_VARIABLE SIMPSONS_OWN_ICON_MADE)
			set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS ${SIMPSONS_PC_PICTURE})
			if(SIMPSONS_OWN_ICON_MADE EQUAL 0)
				file(WRITE ${SIMPSONS_OWN_ICON}/own_icon.rc
					"// the player's own picture (CMakeLists.txt)\n1 ICON \"own_icon.ico\"\n")
				set(SIMPSONS_ICON_RC ${SIMPSONS_OWN_ICON}/own_icon.rc)
				message(STATUS "The executables' icon: ${SIMPSONS_PC_PICTURE}")
			else()
				message(WARNING "${SIMPSONS_PC_PICTURE} could not be made an icon (ports/sdl2/icon/make_ico.py, Pillow)")
			endif()
		endif()
		if(WIN32 AND NOT SIMPSONS_ICON_RC)
			# (the project's: no Pillow needed)
			set(SIMPSONS_OWN_ICON ${CMAKE_BINARY_DIR}/icon)
			file(TO_CMAKE_PATH ${CMAKE_SOURCE_DIR}/ports/sdl2/icon/simpsons.ico SIMPSONS_PROJECT_ICO)
			file(WRITE ${SIMPSONS_OWN_ICON}/project_icon.rc
				"// the project's icon (CMakeLists.txt)\n1 ICON \"${SIMPSONS_PROJECT_ICO}\"\n")
			set(SIMPSONS_ICON_RC ${SIMPSONS_OWN_ICON}/project_icon.rc)
			message(STATUS "The executables' icon: ports/sdl2/icon/simpsons.ico")
		endif()

		# A computer's check of Android's touch screen and its WIDE by the screen's shape (never a player's build): the
		# games with the touch controls drawn (ports/sdl2/touch.c, SIMPSONS_TOUCH) and main.c's --screen WIDTHxHEIGHT,
		# which writes each screen --video-dump names as it is presented (SIMPSONS_TOUCH_CHECK), with SDL's dummy video
		option(SIMPSONS_TOUCH_CHECK "Build the games with Android's touch controls, to check them on a computer" OFF)

		# a game's executable: the window port around 'program', with its first run (ports/sdl2/first_run.c: the assets
		# pack out of the player's ROM set, its window written with Kenney Mini, CC0, ports/sdl2/font); its icon; its
		# pictures (font.bmp, and the CONTROLS page's input_prompts.bmp) beside it, in the .app's Resources on macOS (a
		# bundle, 'identifier' its own: SDL_GetBasePath finds them there), and on Linux the icon's picture beside it
		# (ports/sdl2/icon/simpsons.png: the desktop entries take it); SDL2's library
		# beside it unless it is inside
		# (a ROM set packed as .7z: the LZMA SDK's 7z decoder, public domain, ports/sdl2/lzma, unchanged)
		if(NOT TARGET simpsons_7z)
			file(GLOB SIMPSONS_7Z_SOURCES ${CMAKE_SOURCE_DIR}/ports/sdl2/lzma/*.c)
			add_library(simpsons_7z STATIC ${SIMPSONS_7Z_SOURCES} ports/sdl2/rom_set_7z.c)
			target_include_directories(simpsons_7z PUBLIC ports/sdl2)
			target_compile_definitions(simpsons_7z PRIVATE Z7_EXTRACT_ONLY)
		endif()
		function(simpsons_window target name identifier program)
			add_executable(${target} WIN32 MACOSX_BUNDLE ports/sdl2/main.c ports/sdl2/first_run.c ports/sdl2/controls.c
				ports/sdl2/letters.c)
			target_include_directories(${target} PRIVATE ports/sdl2)
			target_link_libraries(${target} PRIVATE ${program} simpsons_controller_db simpsons_7z ${SIMPSONS_SDL2})
			set_target_properties(${target} PROPERTIES OUTPUT_NAME ${name}
				MACOSX_BUNDLE_BUNDLE_NAME ${name} MACOSX_BUNDLE_GUI_IDENTIFIER ${identifier}
				MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION} MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION})
			if(SIMPSONS_TOUCH_CHECK)
				target_sources(${target} PRIVATE ports/sdl2/touch.c)
				target_compile_definitions(${target} PRIVATE SIMPSONS_TOUCH SIMPSONS_TOUCH_CHECK)
			endif()
			if(SIMPSONS_PAD_CHECK OR SIMPSONS_SWITCH_CHECK)
				target_compile_definitions(${target} PRIVATE SIMPSONS_PAD_CHECK)
			endif()
			if(SIMPSONS_ICON_RC)
				target_sources(${target} PRIVATE ${SIMPSONS_ICON_RC})
			endif()
			if(APPLE)
				target_sources(${target} PRIVATE ports/sdl2/font/font.bmp ports/sdl2/prompts/input_prompts.bmp
					console/art/chevimanports.bmp)
				set_source_files_properties(ports/sdl2/font/font.bmp ports/sdl2/prompts/input_prompts.bmp
					console/art/chevimanports.bmp PROPERTIES MACOSX_PACKAGE_LOCATION Resources)
				if(EXISTS ${CMAKE_SOURCE_DIR}/ports/sdl2/icon/simpsons.icns)
					target_sources(${target} PRIVATE ports/sdl2/icon/simpsons.icns)
					set_source_files_properties(ports/sdl2/icon/simpsons.icns PROPERTIES MACOSX_PACKAGE_LOCATION Resources)
					set_target_properties(${target} PROPERTIES MACOSX_BUNDLE_ICON_FILE simpsons.icns)
				endif()
				# (first_run.c's app_folder: the folder a translocated .app was put in, CoreFoundation's URLs)
				target_link_libraries(${target} PRIVATE "-framework CoreFoundation")
			else()
				add_custom_command(TARGET ${target} POST_BUILD
					COMMAND ${CMAKE_COMMAND} -E copy_if_different ${CMAKE_SOURCE_DIR}/ports/sdl2/font/font.bmp
						${CMAKE_SOURCE_DIR}/ports/sdl2/prompts/input_prompts.bmp
						${CMAKE_SOURCE_DIR}/console/art/chevimanports.bmp $<TARGET_FILE_DIR:${target}>)
			endif()
			if(NOT WIN32 AND NOT APPLE)
				target_link_libraries(${target} PRIVATE m)    # (main.c's)
				if(EXISTS ${CMAKE_SOURCE_DIR}/ports/sdl2/icon/simpsons.png)
					add_custom_command(TARGET ${target} POST_BUILD
						COMMAND ${CMAKE_COMMAND} -E copy_if_different ${CMAKE_SOURCE_DIR}/ports/sdl2/icon/simpsons.png
							$<TARGET_FILE_DIR:${target}>)
				endif()
			endif()
			if(WIN32 AND NOT SIMPSONS_STATIC_SDL2)
				add_custom_command(TARGET ${target} POST_BUILD
					COMMAND ${CMAKE_COMMAND} -E copy_if_different $<TARGET_FILE:SDL2::SDL2> $<TARGET_FILE_DIR:${target}>)
			endif()
		endfunction()

		# The Simpsons Arcade Game, the arcade game as it is: its settings kept (simpsons-arcade.ini), its players' controls in
		# controls.ini
		simpsons_window(simpsons "The Simpsons Arcade Game" io.github.cheviman.simpsons-arcade ${SIMPSONS_WINDOW_PROGRAM})
		# The Simpsons, the console version: its settings in simpsons.ini, OPTIONS > CONTROLS drawing the keys and
		# buttons with Kenney's Input Prompts Pixel (CC0, ports/sdl2/prompts)
		if(TARGET simpsons_console_game)
			simpsons_window(simpsons_console "The Simpsons Mr. Plow Edition" io.github.cheviman.simpsons simpsons_console_game)
			if(SIMPSONS_SWITCH_CHECK)
				# (ports/switch/switch.cmake's definitions, and the Switch's pictures of the buttons)
				target_compile_definitions(simpsons_console_game PUBLIC SIMPSONS_HANDHELD SIMPSONS_SCREEN_WIDE
					SIMPSONS_SYSTEM_EXIT SIMPSONS_DEVICE_CONTROLS)
				target_compile_definitions(simpsons_console PRIVATE SIMPSONS_SWITCH_PROMPTS)
				target_link_libraries(simpsons_console PRIVATE simpsons_prompts simpsons_splash)
			endif()
		endif()

		# The devices' makers (tmnt-port's), which the player runs on a computer with the player's own ROM set: its
		# assets pack as the first run makes it (ports/switch/nsp/rom_pack.c: the decompiled game's ROM set reader and
		# pack writer, so the devices' version), never a byte of the set in them. Simpsons NSP (ports/switch/nsp): The
		# Simpsons' and The Simpsons Arcade Game's .nsps out of the Switch build's pieces (the folder switch beside it), the
		# pack and the player's console keys. Simpsons Anbernic (ports/anbernic/maker): the folder PORTS for an Anbernic
		# H700 handheld's card out of the games' Anbernic build (the folder anbernic beside it) and the pack. Console
		# programs (SDL2 without SDL2main) whose window opens when they are started with nothing, its letters
		# (font.bmp) beside them; the folder dialog COM's on Windows
		if(TARGET simpsons_game_decompiled)
			list(GET SIMPSONS_SDL2 0 SIMPSONS_SDL2_LIBRARY)
			function(simpsons_maker target name definition)
				add_executable(${target} ${ARGN} ports/switch/nsp/rom_pack.c ports/switch/nsp/folder_dialog.c
					ports/sdl2/letters.c)
				target_include_directories(${target} PRIVATE ports/switch/nsp ports/sdl2)
				target_compile_definitions(${target} PRIVATE ${definition})
				target_link_libraries(${target} PRIVATE simpsons_game_decompiled ${SIMPSONS_SDL2_LIBRARY})
				set_target_properties(${target} PROPERTIES OUTPUT_NAME ${name})
				if(WIN32)
					target_link_libraries(${target} PRIVATE ole32 shell32 uuid)
				endif()
				add_custom_command(TARGET ${target} POST_BUILD
					COMMAND ${CMAKE_COMMAND} -E copy_if_different ${CMAKE_SOURCE_DIR}/ports/sdl2/font/font.bmp
						$<TARGET_FILE_DIR:${target}>)
				if(WIN32 AND NOT SIMPSONS_STATIC_SDL2)
					add_custom_command(TARGET ${target} POST_BUILD
						COMMAND ${CMAKE_COMMAND} -E copy_if_different $<TARGET_FILE:SDL2::SDL2> $<TARGET_FILE_DIR:${target}>)
				endif()
			endfunction()
			simpsons_maker(simpsons_nsp "Simpsons NSP" SIMPSONS_NSP_WINDOW ports/switch/nsp/main.c
				ports/switch/nsp/make_nsp.c ports/switch/nsp/crypto.c ports/switch/nsp/formats.c ports/switch/nsp/window.c)
			simpsons_maker(simpsons_anbernic_maker "Simpsons Anbernic" SIMPSONS_ANBERNIC_WINDOW
				ports/anbernic/maker/main.c ports/anbernic/maker/make_ports.c ports/anbernic/maker/window.c)
			target_compile_definitions(simpsons_anbernic_maker PRIVATE
				[[FOLDER_TITLE="The folder for PORTS (the card's Roms)"]])
			# Simpsons APK (ports/android/apk, tmnt-port's): The Simpsons' and The Simpsons Arcade Game's APKs out of the
			# Android build (android/simpsons-base.apk and simpsons-arcade-base.apk beside it), the pack and the player's
			# icon and TV banner, signed with a key of the player's own made once (v2's signature: no Java nor Android SDK
			# on the player's computer; BCryptGenRandom draws the key on Windows)
			simpsons_maker(simpsons_apk_maker "Simpsons APK" SIMPSONS_APK_WINDOW ports/android/apk/main.c
				ports/android/apk/make_apk.c ports/android/apk/zip.c ports/android/apk/sign.c ports/android/apk/key.c
				ports/android/apk/ecdsa.c ports/switch/nsp/crypto.c ports/android/apk/window.c)
			target_compile_definitions(simpsons_apk_maker PRIVATE
				[[FOLDER_TITLE="The folder for The Simpsons Mr. Plow Edition.apk and The Simpsons Arcade Game.apk"]])
			if(WIN32)
				target_link_libraries(simpsons_apk_maker PRIVATE bcrypt)
			endif()
		endif()

		# The Windows package (simpsons_package): what a player downloads, package/simpsons-windows-x64.zip in the build
		# folder (SIMPSONS_PACKAGE_DIR), a folder simpsons with The Simpsons Arcade Game.exe and The Simpsons Mr. Plow Edition.exe (SDL2
		# inside them with SIMPSONS_STATIC_SDL2, else SDL2.dll beside them), the pictures they write with (font.bmp,
		# input_prompts.bmp), the package's README.txt and recomplauncher.json (docs/package: how RecompLauncher sets
		# The Simpsons Mr. Plow Edition up, starts it and shows its settings), the project's LICENSE.txt, and licenses/
		# with the terms of what is in it or what it follows: MAME's and ymfm's (the board's video and sound), SDL2's,
		# SDL_GameControllerDB's, Kenney's and the LZMA SDK's. The two games alone; nothing of the ROM set
		set(SIMPSONS_PACKAGE_DIR ${CMAKE_BINARY_DIR}/package CACHE PATH "Where simpsons_package writes the package")
		if(WIN32 AND TARGET simpsons_console)
			set(SIMPSONS_PACKAGE_NAME simpsons-windows-x64)
			set(SIMPSONS_PACKED ${SIMPSONS_PACKAGE_DIR}/simpsons)
			set(SIMPSONS_PACKED_SDL2 "")
			if(NOT SIMPSONS_STATIC_SDL2)
				set(SIMPSONS_PACKED_SDL2 COMMAND ${CMAKE_COMMAND} -E copy $<TARGET_FILE:SDL2::SDL2> ${SIMPSONS_PACKED})
			endif()
			set(SIMPSONS_PACKED_SDL2_LICENSE "")
			if(SIMPSONS_SDL2_LICENSE)
				list(GET SIMPSONS_SDL2_LICENSE 0 SIMPSONS_SDL2_LICENSE_FILE)
				set(SIMPSONS_PACKED_SDL2_LICENSE COMMAND ${CMAKE_COMMAND} -E copy ${SIMPSONS_SDL2_LICENSE_FILE}
					${SIMPSONS_PACKED}/licenses/SDL2.txt)
			endif()
			set(SIMPSONS_PACKED_LAN "")    # (arcade-lan's terms, where The Simpsons has its LAN game)
			if(TARGET arcade_lan)
				set(SIMPSONS_PACKED_LAN COMMAND ${CMAKE_COMMAND} -E copy ${ARCADE_LAN_DIR}/LICENSE
					${SIMPSONS_PACKED}/licenses/arcade-lan.txt)
			endif()
			file(MAKE_DIRECTORY ${SIMPSONS_PACKAGE_DIR})
			add_custom_target(simpsons_package
				COMMAND ${CMAKE_COMMAND} -E rm -rf ${SIMPSONS_PACKED} ${SIMPSONS_PACKAGE_DIR}/${SIMPSONS_PACKAGE_NAME}.zip
				COMMAND ${CMAKE_COMMAND} -E make_directory ${SIMPSONS_PACKED}/licenses
				COMMAND ${CMAKE_COMMAND} -E copy $<TARGET_FILE:simpsons> $<TARGET_FILE:simpsons_console>
					${CMAKE_SOURCE_DIR}/ports/sdl2/font/font.bmp ${CMAKE_SOURCE_DIR}/ports/sdl2/prompts/input_prompts.bmp
					${CMAKE_SOURCE_DIR}/console/art/chevimanports.bmp
					${CMAKE_SOURCE_DIR}/docs/package/recomplauncher.json
					${SIMPSONS_PACKED}
				${SIMPSONS_PACKED_SDL2}
				COMMAND ${CMAKE_COMMAND} -E copy ${CMAKE_SOURCE_DIR}/docs/package/README.txt ${SIMPSONS_PACKED}/README.txt
				COMMAND ${CMAKE_COMMAND} -E copy ${CMAKE_SOURCE_DIR}/LICENSE ${SIMPSONS_PACKED}/LICENSE.txt
				COMMAND ${CMAKE_COMMAND} -E copy ${CMAKE_SOURCE_DIR}/docs/package/licenses/MAME.txt
					${SIMPSONS_PACKED}/licenses/MAME.txt
				COMMAND ${CMAKE_COMMAND} -E copy ${CMAKE_SOURCE_DIR}/docs/package/licenses/LZMA-SDK.txt
					${SIMPSONS_PACKED}/licenses/LZMA-SDK.txt
				COMMAND ${CMAKE_COMMAND} -E copy ${CMAKE_SOURCE_DIR}/tools/core/konami/reference/ymfm/LICENSE
					${SIMPSONS_PACKED}/licenses/ymfm.txt
				${SIMPSONS_PACKED_SDL2_LICENSE}
				COMMAND ${CMAKE_COMMAND} -E copy ${CMAKE_SOURCE_DIR}/ports/sdl2/controllerdb/LICENSE
					${SIMPSONS_PACKED}/licenses/SDL_GameControllerDB.txt
				COMMAND ${CMAKE_COMMAND} -E copy ${CMAKE_SOURCE_DIR}/ports/sdl2/font/License.txt
					${SIMPSONS_PACKED}/licenses/Kenney-Mini.txt
				COMMAND ${CMAKE_COMMAND} -E copy ${CMAKE_SOURCE_DIR}/ports/sdl2/prompts/License.txt
					${SIMPSONS_PACKED}/licenses/Kenney-Input-Prompts.txt
				${SIMPSONS_PACKED_LAN}
				COMMAND ${CMAKE_COMMAND} -E tar cf ${SIMPSONS_PACKAGE_NAME}.zip --format=zip simpsons
				WORKING_DIRECTORY ${SIMPSONS_PACKAGE_DIR}
				DEPENDS simpsons simpsons_console
				COMMENT "Packing The Simpsons Arcade Game and The Simpsons Mr. Plow Edition: ${SIMPSONS_PACKAGE_NAME}.zip"
				VERBATIM)
		endif()
	else()
		message(WARNING "No SDL2: the games (The Simpsons Arcade Game and The Simpsons Mr. Plow Edition) are not built, only the development "
			"tools. -DSIMPSONS_STATIC_SDL2=ON builds SDL2 from its source into the games, as the packages do; or SDL2 "
			"from the system, on Windows its development package for Visual C++ unpacked in build/downloads/sdl2 "
			"(build/downloads/sdl2/SDL2-2.x.y/cmake)")
	endif()
endif()
