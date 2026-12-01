CC       := clang
CFLAGS   := -std=c17 -O3 -mcpu=native -flto -DNDEBUG -Wall -Wextra
DBGFLAGS := -std=c17 -O1 -g -fsanitize=address,undefined,unsigned-integer-overflow -fno-omit-frame-pointer -Wall -Wextra
LDFLAGS  := -lm

DAY      ?= 1
SRC      := src/$(DAY).c
BIN      := bin/$(DAY)
INPUT    := $(if $(TEST),inputs/$(DAY)_test.txt,inputs/$(DAY).txt)

.PHONY: run debug clean

run: $(BIN)
	@./$(BIN) $(INPUT)

$(BIN): $(SRC) src/io.h src/bench.h
	@mkdir -p bin
	$(CC) $(CFLAGS) $(SRC) -o $@ $(LDFLAGS)

debug: $(SRC) src/io.h
	@mkdir -p bin
	$(CC) $(DBGFLAGS) $(SRC) -o $(BIN)_dbg $(LDFLAGS)
	@./$(BIN)_dbg $(INPUT)

clean:
	rm -rf bin/*
