# wheel emit --parts が分けた C を並列にコンパイルしてつなぐ。Makefile から呼ぶ。
#
#   make -f link.mk -j<数> P=<C のフォルダー> X=<作るもの> CC=… CFLAGS=…

PARTS := $(filter-out $(P)/runtime.o $(P)/host.o,$(patsubst %.c,%.o,$(wildcard $(P)/*.c)))

linked: $(X)

$(P)/%.o: $(P)/%.c $(P)/runtime.c
	$(CC) $(CFLAGS) -gline-tables-only -DWHEEL_HOST -c $< -o $@

$(P)/host.o: $(P)/host.c $(P)/runtime.c wheel1/host.c wheel1/runtime.c wheel1/search.c wheel1/app.c
	$(CC) $(CFLAGS) -gline-tables-only -DWHEEL_HOST -include $< -c wheel1/host.c -o $@

$(X): $(PARTS) $(P)/host.o
	$(CC) $^ -o $@ -Wl,-stack_size,0x10000000
