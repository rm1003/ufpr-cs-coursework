GCC = gcc
AS = as
LD = ld
LD_FLAGS = -dynamic-linker /lib/x86_64-linux-gnu/ld-linux-x86-64.so.2 \
            /usr/lib/x86_64-linux-gnu/crt1.o /usr/lib/x86_64-linux-gnu/crti.o \
            /usr/lib/x86_64-linux-gnu/crtn.o -lc -z noexecstack

FONTES_C = exemplo.c
OBJS_C = $(FONTES_C:.c=.o)
FONTES_S = malloc.s
OBJS_S = $(FONTES_S:.s=.o)
EXECUTAVEL = main

.PHONY: all clean

all: $(EXECUTAVEL)

# Linkando com ld
$(EXECUTAVEL): $(OBJS_C) $(OBJS_S)
	$(LD) -o $@ $(OBJS_C) $(OBJS_S) $(LD_FLAGS)

# Compilação dos arquivos .c para .o
%.o: %.c
	$(GCC) -c $< -o $@

# Montagem dos arquivos .s para .o
%.o: %.s
	$(AS) $< -o $@

# Limpeza dos arquivos gerados
clean:
	rm -f $(OBJS_C) $(OBJS_S) $(EXECUTAVEL)

