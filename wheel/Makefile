# wheel のコンパイラを、保存した種から作る。使うのは Clang だけで、batt と Python は要らない。
#
#   make             種から今のソースのコンパイラを作る。tmp/wheel/wheel
#   make quick       変更を試すためのコンパイラを、種から急いで作る。tmp/wheel/quick
#   make check       今のソースを、種で検査する。前に通った版から変わらない関数は調べ直さない。tmp/wheel/checked
#   make selfhost    自分で作り直しても同じ C が出ることを確かめる
#   make update-bootstrap
#                    selfhost を通った今のコンパイラを次の種にする

CC = clang
CFLAGS = -std=c23 -O2
OUT = ../tmp/wheel
# 分割した実装は、モジュールと同じ名前のフォルダに置く。フォルダ自身は除く。
PARTED := $(patsubst %/.,%,$(wildcard wheel1/*.wh/.))
SOURCES := $(sort $(filter-out $(PARTED),$(wildcard wheel1/*.wh)) $(wildcard wheel1/*.wh/*.wh))
HOST = wheel1/host.c wheel1/runtime.c wheel1/search.c wheel1/app.c

.PHONY: all quick check selfhost update-bootstrap clean
.DELETE_ON_ERROR:

all: $(OUT)/wheel

$(OUT)/seed: bootstrap/wheel1.c bootstrap/host.c bootstrap/runtime.c
	mkdir -p $(OUT)
	$(CC) $(CFLAGS) -DWHEEL_HOST -include bootstrap/wheel1.c -o $@ bootstrap/host.c

# 種が今のソースから作った C には種の C 出力と runtime.c が使われるので、もう一世代作って日常に使う。
# C は書き終えてから名前を付け、途中で止められても半端なものを残さない。
# 間の世代は一度しか動かさないので、最適化しない。
$(OUT)/first.c: $(OUT)/seed $(SOURCES)
	$(OUT)/seed emit wheel1 > $@.new
	mv -f $@.new $@

$(OUT)/first: $(OUT)/first.c $(HOST)
	$(CC) $(CFLAGS) -O0 -DWHEEL_HOST -include $< -o $@ wheel1/host.c

$(OUT)/wheel.c: $(OUT)/first
	$(OUT)/first emit wheel1 > $@.new
	mv -f $@.new $@

$(OUT)/wheel: $(OUT)/wheel.c
	$(CC) $(CFLAGS) -DWHEEL_HOST -include $< -o $@ wheel1/host.c

$(OUT)/next.c: $(OUT)/wheel
	$(OUT)/wheel emit wheel1 > $@.new
	mv -f $@.new $@

# 一世代だけ作り、最適化しない。出す C は種と同じ世代のもので、動きも遅いので、日常には使わない。
# 最適化しない C は一段の呼び出しに使うスタックが大きいので、main のスタックを広げる。
quick: $(OUT)/quick

$(OUT)/quick.c: $(SOURCES) | $(OUT)/seed
	$(OUT)/seed emit wheel1 > $@.new
	mv -f $@.new $@

$(OUT)/quick: $(OUT)/quick.c $(HOST)
	$(CC) $(CFLAGS) -O0 -gline-tables-only -DWHEEL_HOST -include $< -o $@ wheel1/host.c -Wl,-stack_size,0x10000000

# 答えは、すべてを調べる wheel check と同じ。保存は通ったときだけ書き換わり、種が変われば使わない。
check: $(OUT)/seed
	@$(OUT)/seed check --saved $(OUT)/checked wheel1 > $(OUT)/checked.out || { cat $(OUT)/checked.out; exit 1; }
	@head -1 $(OUT)/checked.out

selfhost: $(OUT)/next.c
	cmp $(OUT)/wheel.c $(OUT)/next.c
	@echo "SELF-HOST FIXED POINT OK"

# sources.txt は、種を作ったソースの版を示す。
update-bootstrap: selfhost
	cp -f $(OUT)/wheel.c bootstrap/wheel1.c
	cp -f $(HOST) bootstrap/
	shasum -a 256 $(SOURCES) $(HOST) > bootstrap/sources.txt

clean:
	rm -rf $(OUT)
