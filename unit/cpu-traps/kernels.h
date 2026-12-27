#pragma once

// Every handler adds its number and its return address to the log in the internal RAM.
#define ENTRY_LOG 0xFA50
#define ENTRY_LOG_WORDS 4
#define ENTRY_INTERRUPT 1
#define ENTRY_OVERFLOW 2
#define LOWEST_STKOV 0xF600
