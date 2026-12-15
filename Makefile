CC=gcc
CFLAGS=-Wall -pedantic -ansi -O2
INCDIR=MODULE_IMAGE/include
LIBDIR=MODULE_IMAGE
SRCDIR=src
OBJDIR=obj
BINDIR=bin

SRCS=$(SRCDIR)/moments.c $(SRCDIR)/RAG.c $(SRCDIR)/merge.c $(SRCDIR)/main.c
OBJS=$(OBJDIR)/moments.o $(OBJDIR)/RAG.o $(OBJDIR)/merge.o $(OBJDIR)/main.o

TEST_SRCS=$(SRCDIR)/moments.c $(SRCDIR)/RAG.c $(SRCDIR)/merge.c $(SRCDIR)/test.c
TEST_OBJS=$(OBJDIR)/moments.o $(OBJDIR)/RAG.o $(OBJDIR)/merge.o $(OBJDIR)/test.o

TARGET=$(BINDIR)/segment
TEST_TARGET=$(BINDIR)/test

all: $(TARGET)

$(TARGET): $(OBJS) $(LIBDIR)/libimage.a
	@mkdir -p $(BINDIR)
	$(CC) $(CFLAGS) -o $@ $(OBJS) -L$(LIBDIR) -limage -lm

$(TEST_TARGET): $(TEST_OBJS) $(LIBDIR)/libimage.a
	@mkdir -p $(BINDIR)
	$(CC) $(CFLAGS) -o $@ $(TEST_OBJS) -L$(LIBDIR) -limage -lm

$(OBJDIR)/%.o: $(SRCDIR)/%.c
	@mkdir -p $(OBJDIR)
	$(CC) $(CFLAGS) -I$(INCDIR) -I$(SRCDIR) -c $< -o $@

$(LIBDIR)/libimage.a:
	$(MAKE) -C $(LIBDIR)

test: $(TEST_TARGET)
	./$(TEST_TARGET)

clean:
	rm -rf $(OBJDIR) $(BINDIR)

.PHONY: all clean test
