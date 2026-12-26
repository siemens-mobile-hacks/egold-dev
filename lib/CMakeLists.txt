execute_process(
	COMMAND ${C166_CLANG} ${C166_MODEL} -print-libgcc-file-name
	OUTPUT_VARIABLE c166_builtins
	OUTPUT_STRIP_TRAILING_WHITESPACE
	COMMAND_ERROR_IS_FATAL ANY
)

add_library(egold INTERFACE)
target_sources(egold INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/sio.c ${CMAKE_CURRENT_SOURCE_DIR}/wdt.c)
target_link_libraries(egold INTERFACE printf ${c166_builtins})
target_include_directories(egold INTERFACE ${CMAKE_CURRENT_SOURCE_DIR})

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

function(egold_app target)
	egold_image(${target} ram ${CMAKE_CURRENT_FUNCTION_LIST_DIR}/init/start.S ${ARGN})
	target_link_libraries(${target}.elf PRIVATE egold)
endfunction()
