charpad: charpad.c
	# (CC) expands to cc 
	# Wall - all warnings 
	# (Wextra and pedantic) - more warnings
	# std=c99 - c standard to use (c99 allows to declare variables within a function)
	# make only recompiles if the timestamp on the executable date is before the date on
	# the file
	$(CC) charpad.c -o charpad -Wall -Wextra -pedantic -std=c99
