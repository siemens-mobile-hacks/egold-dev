function(add_unit_test name)
	egold_app(${name} test.c ${ARGN})
endfunction()

add_unit_test(startup startup/test.c)
add_unit_test(printf-output printf/test.c)
