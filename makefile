CC := gcc
LD := ld

CFLAGS := -Wall -O1 -std=c99 -Wno-missing-braces -fsanitize=address 
LINKS := -lraylib -lGL -lm -lpthread -ldl -lrt -lX11

source_files := $(shell find src/cfiles -name *.c)

app: $(source_files)
	mkdir -p app
	$(CC) -I src/headers -L src/lib $(CFLAGS) $(source_files) $(LINKS) -o app/app

.PHONY: clean
clean:
	rm -rf app