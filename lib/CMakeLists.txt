execute_process(
	COMMAND ${C166_CLANG} ${C166_MODEL} -print-libgcc-file-name
	OUTPUT_VARIABLE c166_builtins
	OUTPUT_STRIP_TRAILING_WHITESPACE
	COMMAND_ERROR_IS_FATAL ANY
)

add_library(egold INTERFACE)
target_sources(egold INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/irq.c ${CMAKE_CURRENT_SOURCE_DIR}/sio.c ${CMAKE_CURRENT_SOURCE_DIR}/wdt.c)
target_link_libraries(egold INTERFACE printf ${c166_builtins})

function(egold_image name script)
	set(target ${name}.elf)
	add_executable(${target} ${ARGN})
	set(linker_script ${CMAKE_CURRENT_FUNCTION_LIST_DIR}/ld/${script}.ld)
	set_target_properties(${target} PROPERTIES SUFFIX "" LINK_DEPENDS ${linker_script})
	target_link_options(${target} PRIVATE -Wl,-T,${linker_script} -Wl,-Map,${name}.map)
	add_custom_command(OUTPUT ${name}.bin
		COMMAND ${C166_OBJCOPY} -O binary $<TARGET_FILE:${target}> ${name}.bin
		DEPENDS ${target}
		VERBATIM)
	add_custom_target(${name} ALL DEPENDS ${name}.bin)
endfunction()

function(egold_copy_loader target loader name)
	set(loader_image $<TARGET_FILE_DIR:${loader}.elf>/${loader}.bin)
	add_custom_command(OUTPUT ${name}
		COMMAND ${CMAKE_COMMAND} -E copy ${loader_image} ${name}
		DEPENDS ${loader} ${loader_image}
		VERBATIM)
	add_custom_target(${name}-copy DEPENDS ${name})
	add_dependencies(${target} ${name}-copy)
endfunction()

# boot.sh loads TARGET.bin with TARGET.loader.bin. With KEEP_WATCHDOG this loader leaves the internal watchdog running,
# and TARGET.restart-loader.bin loads the application again after a reset.
function(egold_app target)
	cmake_parse_arguments(PARSE_ARGV 1 APP KEEP_WATCHDOG "" "")
	egold_image(${target} ram ${CMAKE_CURRENT_FUNCTION_LIST_DIR}/init/start.S ${APP_UNPARSED_ARGUMENTS})
	target_link_libraries(${target}.elf PRIVATE egold)
	if(APP_KEEP_WATCHDOG)
		egold_copy_loader(${target} ramloader-watchdog ${target}.loader.bin)
		egold_copy_loader(${target} ramloader ${target}.restart-loader.bin)
	else()
		egold_copy_loader(${target} ramloader ${target}.loader.bin)
	endif()
endfunction()
