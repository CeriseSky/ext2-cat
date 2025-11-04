APP_NAME=application

SRC=src

OBJS=$(patsubst $(SRC)/%.c,$(TMP)/%.o,\
       $(shell find $(SRC) -type f -name "*.c"))

BIN=bin
TMP=$(BIN)/tmp
OUTPUT_DIRS=$(BIN) \
            $(TMP) \
            $(patsubst $(SRC)/%,$(TMP)/%,$(shell find $(SRC) -type d)) \
            $(TMP)/libs \

CC=gcc
LD=gcc

DEBUG_CFLAGS=-DVERBOSE
CFLAGS=-O2 -std=c89 -Werror $(DEBUG_CFLAGS)
LDFLAGS=

.PHONY: dirs clean all executable

all: dirs executable .WAIT clean

executable: dirs $(OBJS) $(BIN)/$(APP_NAME)

dirs: $(OUTPUT_DIRS)

clean:
	rm -r $(TMP) 

$(OUTPUT_DIRS):
	mkdir -p $@

$(OBJS): $(TMP)/%.o: $(SRC)/%.c dirs
	$(CC) -c $(CFLAGS) $< -o $@

$(BIN)/$(APP_NAME): dirs $(OBJS) $(LIBS_OBJS)
	$(LD) $(LDFLAGS) $(OBJS) $(LIBS_OBJS) -o $@

