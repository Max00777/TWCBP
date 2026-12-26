CC := gcc
LD := ld

CFLAGS := -lraylib -lGL -lm -lpthread -ldl -lrt -lX11 -Wall

source_files := $(shell find src/cfiles -name *.c)

app: $(source_files)
	mkdir -p app
	$(CC) -I src/headers $(CFLAGS) $(source_files) -o app/app

.PHONY: clean
clean:
	rm -rf app