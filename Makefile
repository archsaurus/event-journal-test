BUILD := build

LIBDIR := $(BUILD)/lib
BINDIR := $(BUILD)/bin

INCDIR := include

CXX	?= g++
CXXFLAGS = -std=c++17 -Wall -Wextra -fPIC -O2 -g
CXXFLAGS += -I$(INCDIR)
CXXFLAGS += -MMD -MP

LDFLAGS = -pthread

LIB_SRC := $(wildcard src/*.cpp)
LIB_OBJ := $(patsubst src/%.cpp,$(BUILD)/%.o,$(LIB_SRC))

APP_SRC := $(wildcard app/*.cpp)
APP_OBJ := $(patsubst app/%.cpp,$(BUILD)/%.o,$(APP_SRC))

LIB_SO := $(LIBDIR)/liblogger.so
APP_BIN := $(BINDIR)/log_app

.PHONY: all lib app clean install uninstall

all: lib app

lib: $(LIB_SO)

app: $(APP_BIN)

$(LIB_SO): $(LIB_OBJ) | $(LIBDIR)
	$(CXX) -shared -o $@ $^ $(LDFLAGS)

$(APP_BIN): $(APP_OBJ) $(LIB_SO) | $(BINDIR)
	$(CXX) -o $@ $(APP_OBJ) -L$(LIBDIR) -llogger $(LDFLAGS) \
		-Wl,-rpath,$(LIBDIR)

$(BUILD)/%.o: src/%.cpp $(wildcard $(INCDIR)/**/*.hpp) | $(BUILD)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(BUILD)/%.o: app/%.cpp $(wildcard $(INCDIR)/**/*.hpp) | $(BUILD)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(BUILD):
	@mkdir -p $(BUILD)

$(LIBDIR):
	@mkdir -p $(LIBDIR)

$(BINDIR):
	@mkdir -p $(BINDIR)

-include $(LIB_OBJ:.o=.d) $(APP_OBJ:.o=.d)

clean:
	@$(RM) -rf $(BUILD)

install: $(LIB_SO)
	install -d $(DESTDIR)/usr/local/lib
	install -m 755 $(LIB_SO) $(DESTDIR)/usr/local/lib/
	install -d $(DESTDIR)/usr/local/include/logger
	install -m 644 $(INCDIR)/logger/*.hpp $(DESTDIR)/usr/local/include/logger/

uninstall:
	rm -f $(DESTDIR)/usr/local/lib/liblogger.so
	rm -rf $(DESTDIR)/usr/local/include/logger
