# wheel のコンパイラを、保存した種から作る。使うのは Clang だけで、batt と Python は要らない。
#
#   make             種から今のソースのコンパイラを作る。tmp/wheel/wheel
#   make quick       変更を試すためのコンパイラを、種から作る。変わった所だけを作り直す。tmp/wheel/quick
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

.PHONY: always all quick check selfhost update-bootstrap clean
.DELETE_ON_ERROR:

all: $(OUT)/wheel $(OUT)/wheel.c

$(OUT)/seed: bootstrap/wheel1.c bootstrap/host.c bootstrap/runtime.c
	mkdir -p $(OUT)
	$(CC) $(CFLAGS) -DWHEEL_HOST -include bootstrap/wheel1.c -o $@ bootstrap/host.c -Wl,-stack_size,0x10000000

# コンパイラは、実装のファイルごとに分けた C から作る。C は中身が変わったときだけ書き直されるので、
# 変わったものだけを並列にコンパイルする。規則は link.mk にある。
JOBS := $(shell getconf _NPROCESSORS_ONLN)
LINK = @$(MAKE) -f link.mk -s -j$(JOBS) CC='$(CC)' CFLAGS='$(CFLAGS)'

# 種が今のソースから作る。前に作ったときから変わらない関数は調べ直さず、影響のない C も作り直さない。
# 種の C 出力と runtime.c を使うので、出力を変えたときの効果は、次の世代の wheel に出る。
quick: $(OUT)/quick

$(OUT)/quick.d/saved: $(SOURCES) | $(OUT)/seed
	$(OUT)/seed emit --parts $(OUT)/quick.d wheel1

# つなぎ直すかどうかは、C の中身を見て link.mk が決める。
$(OUT)/quick: $(OUT)/quick.d/saved $(HOST) always
	$(LINK) P=$(OUT)/quick.d X=$@

$(OUT)/wheel.d/saved: $(OUT)/quick
	$(OUT)/quick emit --parts $(OUT)/wheel.d wheel1

$(OUT)/wheel: $(OUT)/wheel.d/saved $(HOST) always
	$(LINK) P=$(OUT)/wheel.d X=$@

# 種にするのは一枚の C。書き終えてから名前を付け、途中で止められても半端なものを残さない。
$(OUT)/wheel.c: $(OUT)/quick
	$(OUT)/quick emit wheel1 > $@.new
	mv -f $@.new $@

$(OUT)/next.c: $(OUT)/wheel
	$(OUT)/wheel emit wheel1 > $@.new
	mv -f $@.new $@

# 答えは、すべてを調べる wheel check と同じ。保存は通ったときだけ書き換わり、種が変われば使わない。
check: $(OUT)/seed
	@$(OUT)/seed check --saved $(OUT)/checked wheel1 > $(OUT)/checked.out || { cat $(OUT)/checked.out; exit 1; }
	@head -1 $(OUT)/checked.out

selfhost: $(OUT)/wheel.c $(OUT)/next.c
	cmp $(OUT)/wheel.c $(OUT)/next.c
	@echo "SELF-HOST FIXED POINT OK"

# sources.txt は、種を作ったソースの版を示す。今のコンパイラは新しい種と同じソースから作ったので、そのまま seed に使う。
update-bootstrap: selfhost
	cp -f $(OUT)/wheel.c bootstrap/wheel1.c
	cp -f $(HOST) bootstrap/
	shasum -a 256 $(SOURCES) $(HOST) > bootstrap/sources.txt
	cp -f $(OUT)/wheel $(OUT)/seed

clean:
	rm -rf $(OUT)
