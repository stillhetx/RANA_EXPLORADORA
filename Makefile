CC=g++ -Isrc/include -Lsrc/lib
CCFLANG=-lmingw32 -lSDL2main -lSDL2 -lSDL2_image -lSDL2_ttf
IMGUI= imgui.cpp imgui_demo.cpp imgui_draw.cpp imgui_impl_sdl2.cpp imgui_impl_sdlrenderer2.cpp imgui_tables.cpp imgui_widgets.cpp     
IMGUII= src/include/imgui/imgui.cpp src/include/imgui/imgui_demo.cpp src/include/imgui/imgui_draw.cpp src/include/imgui/imgui_impl_sdl2.cpp src/include/imgui/imgui_impl_sdlrenderer2.cpp src/include/imgui/imgui_tables.cpp src/include/imgui/imgui_widgets.cpp     
TESTLANG=-lmingw32

all: 
	$(CC) src/lib/*.o -o main main.cpp  $(CCFLANG) 
imgui:
	$(CC) -c $(IMGUI) $(CCFLANG)
test:
	g++ -Isrc/include/imgui -Isrc/include -Lsrc/lib -c $(IMGUII) $(CCFLANG)

clean:
	rm *.o	

move:
	mv *.o src/lib