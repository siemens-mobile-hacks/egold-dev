egold_image(ramloader loader ramloader.S)

# Leaves the internal watchdog running: DISWDT cannot be undone.
egold_image(ramloader-watchdog loader ramloader.S)
target_compile_definitions(ramloader-watchdog.elf PRIVATE KEEP_WATCHDOG)
