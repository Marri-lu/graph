COMMON_SRC = main.c input.c ui_graph.c queue.c
LIB_SRC = graph.c
HEADERS = $(wildcard *.h)

COMMON_OBJ = $(COMMON_SRC:.c=.o)
LIB_OBJ = $(LIB_SRC:.c=.o)

TARGET = lab5
LIB = libgraph.a

all: $(TARGET)

$(TARGET): $(COMMON_OBJ) $(LIB)
	gcc -o $@ $(COMMON_OBJ) -L. -lgraph -lgvc -lcgraph -lreadline

$(LIB): $(LIB_OBJ)
	ar rcs $@ $^

%.o: %.c $(HEADERS)
	gcc -c $< -o $@

clean:
	rm -f $(TARGET) $(LIB) $(COMMON_OBJ) $(LIB_OBJ)
