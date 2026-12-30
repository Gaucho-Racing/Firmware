# Commands
PYTHON = python3

# Directories
INC_DIR = Inc
TEST_DIR = Test
PARSER_DIR = Parser

# Files
SPEC = $(PARSER_DIR)/spec_gen.go
HEADERS = $(addprefix $(INC_DIR)/,GRCAN_BUS_ID.h GRCAN_NODE_ID.h GRCAN_CUSTOM_ID.h GRCAN_MSG_ID.h GRCAN_MSG_DATA.h)
TEST_HEADERS = $(addprefix $(TEST_DIR)/Inc/,GRCAN_BUS_ID.h GRCAN_NODE_ID.h GRCAN_CUSTOM_ID.h GRCAN_MSG_ID.h GRCAN_MSG_DATA.h)

.PHONY: all clean spec headers test_headers

all: spec headers test_headers
	for file in $(SPEC) $(HEADERS) $(TEST_HEADERS); do \
		if [ -f "$$file" ]; then \
			echo "Successfully generated $$file"; \
		else \
			echo "Error: $$file was not generated."; \
			exit 1; \
		fi; \
	done

clean:
	rm -f $(SPEC) $(HEADERS) $(TEST_HEADERS)

spec:
	$(PYTHON) $(PARSER_DIR)/GRCANparser.py

headers:
	$(PYTHON) $(PARSER_DIR)/GRCANheaders.py

# Test/Src/autogen_can_msg_layout_test.c checks these
test_headers:
	$(PYTHON) $(PARSER_DIR)/GRCANheaders.py $(TEST_DIR)/DBC $(TEST_DIR)/Inc
