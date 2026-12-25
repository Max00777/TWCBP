TWCBP

TODO:
loooots of things
ADD WINDOWS SUPPORT


This is the first game i'm making, by myself if not for my dearest helping me with the assets
It will be, when finished (hopefully), my submission to the Troubadour Game Jam Winter 2026 (the first game jam that i participate in)
I have not yet found a license to put the game under but essentially,

You are free to use, modify and republish this game in any way you want as long as you do not intend harm to anyone or anything WITH THE EXCEPTION OF : 
DO NOT, i repeat DO NOT use this to train ANY "AI" model or even "feed" any "AI" the source code OR the app itself (or any depictions of it).

basically, Copyleft, but NO AI NO AI NO AI NO AI NO AI



Compiling shenanigans (makefile fail mostly) (i can prolly delete that)
gcc main.c roam.c roam.h gui.c gui.h -lraylib -lGL -lm -lpthread -ldl -lrt -lX11 -o game

build/%.o: src/%.c
	mkdir -p $(dir $@)
	$(CC) -c -I src/headers $(CFLAGS) $(patsubst build/%.o, src/cfiles/%.c, $@) -o $@

.PHONY: link
link: $(object_files)
	mkdir -p app
	$(LD) -n -o app/game $(object_files)