CC       = gcc
CFLAGS   = -g -Wno-implicit-function-declaration -Wno-implicit-int -Wno-old-style-definition
INCLUDES = -Iinclude
LDLIBS   = -lm    

SRCDIR = src
BUILDDIR = build
OBJDIR = build/obj
BINDIR = build/bin
TARGET = main   

SOURCES = $(wildcard $(SRCDIR)/*.c)
OBJECTS = $(SOURCES:$(SRCDIR)/%.c=$(OBJDIR)/%.o)

all: $(TARGET)
	mkdir -p $(BINDIR)
	mv $(TARGET) $(BINDIR)

$(TARGET): $(OBJECTS)
	$(CC) $^ $(LDLIBS) -o $@ 

$(OBJDIR)/%.o: $(SRCDIR)/%.c
	@mkdir -p $(OBJDIR)
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

clean:
	rm -rf $(BUILDDIR) 
