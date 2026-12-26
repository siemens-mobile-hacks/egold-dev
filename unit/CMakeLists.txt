function(add_peripheral_test name)
	egold_app(${name} test.c ${ARGN})
	target_include_directories(${name}.elf PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
	target_compile_options(${name}.elf PRIVATE -Werror)
endfunction()

add_peripheral_test(startup startup/test.c)
add_peripheral_test(printf-output printf/test.c)
add_peripheral_test(wdt wdt/test.c)
