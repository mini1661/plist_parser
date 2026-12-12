CC = $(shell xcrun --sdk macosx --find clang)
SDK = $(shell xcrun --sdk macosx --show-sdk-path)

CFLAGS := -isysroot $(SDK) -I./include -arch arm64
LDFLAGS := -L$(SDK)/usr/lib

SRC = $(wildcard src/*.c)

all: $(SRC)
	$(CC) $(CFLAGS) $(LDFLAGS) -o plist_parser $^

clean:
	@rm -rf ./plist_parser
	@rm -rf ./*.o
