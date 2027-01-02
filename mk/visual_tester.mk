# Opt-in display check. No dependency from normal builds, tests or CI runs.
VISUAL_OUTPUT := $(LIBFT_OUTPUT_PREFIX)Test/visual_tester
VISUAL_LIBS := $(LIBFT_GLOBAL_GPGR_TARGET) $(Graphics/Animation_OUTPUT) $(LIBFT_GLOBAL_DUMB_TARGET)
VISUAL_FLAGS := -std=c++17 -O2 -Wall -Wextra -Werror
ifeq ($(OS),Windows_NT)
VISUAL_OUTPUT := $(VISUAL_OUTPUT).exe
VISUAL_SYSTEM := -pthread -lz -lws2_32 -lgdi32 -lwinmm -ldbghelp -lopengl32
else ifeq ($(shell uname -s),Darwin)
VISUAL_SYSTEM := -pthread -lz -framework OpenGL -framework Cocoa -lobjc
else
VISUAL_SYSTEM := -Wl,--exclude-libs,ALL -pthread -lz -lX11 -lGL -ldl
endif

VISUAL_LINK := -Wl,--start-group $(VISUAL_LIBS) -Wl,--end-group
ifeq ($(UNAME_S),Darwin)
VISUAL_LINK := $(VISUAL_LIBS)
endif

.PHONY: visual-tester
visual-tester: $(VISUAL_LIBS)
	@mkdir -p $(dir $(VISUAL_OUTPUT))
	$(CXX) $(VISUAL_FLAGS) Test/Visual/main.cpp $(VISUAL_LINK) $(VISUAL_SYSTEM) -o $(VISUAL_OUTPUT)

ifeq ($(OS),Windows_NT)
.PHONY: visual-tester-discrete
visual-tester-discrete: $(VISUAL_LIBS)
	@mkdir -p $(dir $(VISUAL_OUTPUT))
	$(CXX) $(VISUAL_FLAGS) -DFT_REQUEST_DISCRETE Test/Visual/main.cpp $(VISUAL_LINK) $(VISUAL_SYSTEM) -o $(LIBFT_OUTPUT_PREFIX)Test/visual_tester_discrete.exe
endif
