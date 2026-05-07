CC := gcc
CFLAGS ?= -std=c11 -O2 -Wall -Wextra -pedantic
ifeq ($(OS),Windows_NT)
CFLAGS += -DYY_NO_UNISTD_H
else
CFLAGS += -D_POSIX_C_SOURCE=200809L -D_DEFAULT_SOURCE
endif
TARGET := hlvm_moar6
NQP ?= nqp
SRCS := main.c src_frontend.c frontend/ast/ast.c frontend/generated/parser.tab.c frontend/generated/lex.yy.c

all: $(TARGET)

$(TARGET): $(SRCS)
	$(CC) $(CFLAGS) $(SRCS) -o $(TARGET)

demo: $(TARGET)
	mkdir -p output
	./$(TARGET) build-run samples/demo_main.hlir output/demo_main.m6bc --json output/demo_main.json

loop: $(TARGET)
	mkdir -p output
	./$(TARGET) build-run samples/loop_sum.hlir output/loop_sum.m6bc --json output/loop_sum.json

calc: $(TARGET)
	mkdir -p output
	./$(TARGET) build samples/calculator.src output/calculator.m6bc --json output/calculator.json

calc-moar: $(TARGET)
	mkdir -p output
	./$(TARGET) emit-nqp samples/calculator.src output/calculator.nqp --json output/calculator.json
	$(NQP) --setting=NULL --no-regex-lib --target=mbc --output=output/calculator.moarvm output/calculator.nqp

listing: calc-moar
	sh ./show_moarvm_listing.sh

clean:
	rm -f $(TARGET)
	rm -rf output

.PHONY: all demo loop calc calc-moar listing clean
