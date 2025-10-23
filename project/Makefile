# ===== settings =====
CC      := gcc
CFLAGS  := -O2 -fPIC -Iinclude -Wall -Wextra
LDFLAGS :=
AR      := ar
ARFLAGS := rcs

SRCDIR  := src
INCDIR  := include
APPDIR  := app
LIBDIR  := lib

STATIC  := $(LIBDIR)/libcalc.a
SHARED  := $(LIBDIR)/libcalc.so

APP_SHARED := $(APPDIR)/main_shared
APP_STATIC := $(APPDIR)/main_static
APP_DLOPEN := $(APPDIR)/main_dynamic

OBJS := $(SRCDIR)/calc.o

# ===== rules =====
.PHONY: all clean dirs run-shared run-static run-dynamic

all: dirs $(STATIC) $(SHARED) $(APP_SHARED) $(APP_STATIC) $(APP_DLOPEN)

dirs:
	@mkdir -p $(LIBDIR) $(APPDIR)

# 객체
$(SRCDIR)/calc.o: $(SRCDIR)/calc.c $(INCDIR)/calc.h
	$(CC) $(CFLAGS) -c $< -o $@

# 정적 라이브러리
$(STATIC): $(OBJS) | dirs
	$(AR) $(ARFLAGS) $@ $(OBJS)

# 공유 라이브러리
$(SHARED): $(OBJS) | dirs
	$(CC) -shared -o $@ $(OBJS)

# 공유 라이브러리에 링크된 실행파일 (rpath로 ./lib 찾아가게 설정)
$(APP_SHARED): $(APPDIR)/main.c $(SHARED)
	$(CC) $(CFLAGS) $< -L$(LIBDIR) -lcalc -Wl,-rpath,'$$ORIGIN/../lib' -o $@

# 정적 라이브러리에 강제 링크된 실행파일
$(APP_STATIC): $(APPDIR)/main.c $(STATIC)
	$(CC) $(CFLAGS) $< -Wl,-Bstatic -L$(LIBDIR) -lcalc -Wl,-Bdynamic -o $@

# dlopen 예제 (공유 라이브러리 필요)
$(APP_DLOPEN): $(APPDIR)/main_dynamic.c $(SHARED)
	$(CC) $(CFLAGS) $< -ldl -o $@

clean:
	rm -f $(SRCDIR)/*.o
	rm -f $(STATIC) $(SHARED)
	rm -f $(APP_SHARED) $(APP_STATIC) $(APP_DLOPEN)

# 편의 실행 타깃
run-shared: $(APP_SHARED)
	@echo "== run shared =="; $(APP_SHARED) 6 3

run-static: $(APP_STATIC)
	@echo "== run static =="; $(APP_STATIC) 6 3

run-dynamic: $(APP_DLOPEN) $(SHARED)
	@echo "== run dynamic =="; $(APP_DLOPEN) 6 3

	DEBUGFLAGS := -g -O0

app/gugudan: app/gugudan.c
	$(CC) $(DEBUGFLAGS) -o $@ $<

.PHONY: dbg-gugu
dbg-gugu: app/gugudan
	@echo "Built: app/gugudan (with -g -O0)"

	PROFFLAGS := -pg -O2 -fno-omit-frame-pointer -Iinclude

.PHONY: prof-build prof-run prof-report

prof-build: clean
	@mkdir -p $(LIBDIR) $(APPDIR)
	$(CC) $(PROFFLAGS) -c src/calc.c -o src/calc.pg.o
	$(CC) -shared -o $(SHARED) src/calc.pg.o
	$(CC) $(PROFFLAGS) app/main.c -L$(LIBDIR) -lcalc -Wl,-rpath,'$$ORIGIN/../lib' -o $(APP_SHARED).pg

prof-run: prof-build
	@echo "== run (generate gmon.out) =="
	$(APP_SHARED).pg 60000 3   # 연산량을 크게 해서 샘플 충분히
	@echo "done."

prof-report:
	gprof $(APP_SHARED).pg gmon.out > gprof_report.txt
	@echo "Report: gprof_report.txt"